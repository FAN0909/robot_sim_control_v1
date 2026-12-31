#include "glview.h"
#include "log.h"

#include <QMatrix4x4>
#include <QMouseEvent>
#include <QOpenGLContext>
#include <QOpenGLShaderProgram>
#include <QWheelEvent>
#include <QtMath>
#include <cmath>
#include <cstddef>

namespace {
constexpr char vertexShader[] = R"(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
uniform vec3 center;
uniform float extent;
uniform mat4 camera;
out vec3 faceNormal;
// 将模型顶点投影到屏幕，并把法线传给片元着色器。
void main()
{
    gl_Position = camera * vec4((position - center) / extent, 1.0);
    faceNormal = normal;
}
)";

constexpr char fragmentShader[] = R"(#version 330 core
in vec3 faceNormal;
out vec4 color;
// 根据表面法线计算模型颜色的明暗。
void main()
{
    vec3 light = normalize(vec3(-0.35, -0.65, 1.0));
    float diffuse = max(dot(normalize(faceNormal), light), 0.0);
    color = vec4(vec3(0.33, 0.62, 0.98) * (0.42 + 0.58 * diffuse), 1.0);
}
)";

constexpr char gridVertexShader[] = R"(#version 330 core
uniform mat4 worldFromClip;
uniform float floorHeight;
out vec2 groundXY;

// 用一个三角形覆盖视口，并求出屏幕位置在地面上的对应坐标。
void main()
{
    const vec2 corners[3] = vec2[3](vec2(-1, -1), vec2(3, -1), vec2(-1, 3));
    vec2 clip = corners[gl_VertexID];
    gl_Position = vec4(clip, 0.0, 1.0);
    vec3 origin = (worldFromClip * vec4(clip, 0.0, 1.0)).xyz;
    vec3 ray = (worldFromClip * vec4(0.0, 0.0, 1.0, 0.0)).xyz;
    if (abs(ray.z) < 0.00001) {
        // 正交相机完全平视时，地面投影没有面积。
        gl_Position = vec4(2.0, 2.0, 0.0, 1.0);
        groundXY = vec2(0.0);
        return;
    }
    groundXY = origin.xy + ray.xy * ((floorHeight - origin.z) / ray.z);
}
)";

constexpr char gridFragmentShader[] = R"(#version 330 core
in vec2 groundXY;
uniform vec3 background;
out vec4 color;

// 计算当前像素与最近网格线的距离，淡化密集到无法分辨的线条。
float gridLine(float spacing)
{
    vec2 cell = groundXY / spacing;
    vec2 pixel = max(fwidth(cell), vec2(0.000001));
    vec2 distanceInPixels = abs(fract(cell + 0.5) - 0.5) / pixel;
    vec2 line = (1.0 - smoothstep(vec2(0.15), vec2(1.0), distanceInPixels))
              * (1.0 - smoothstep(vec2(0.2), vec2(0.5), pixel));
    return max(line.x, line.y);
}

// 绘制重复的细线和主线，每五个小格对应一个大格。
void main()
{
    vec3 fine = mix(background, vec3(0.21, 0.29, 0.38), gridLine(0.2));
    color = vec4(mix(fine, vec3(0.31, 0.41, 0.52), gridLine(1.0)), 1.0);
}
)";
}

// 创建视口，设置初始视角和鼠标操作提示。
GLView::GLView(QWidget *parent) : QOpenGLWidget(parent)
{
    resetView();
    setToolTip(tr("左键拖动旋转，右键拖动平移，滚轮缩放"));
}

// 视口销毁时释放其持有的 OpenGL 资源。
GLView::~GLView()
{
    if (context()) {
        disconnect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &GLView::releaseGL);
        releaseGL();
    }
}

// 将旋转角度、缩放比例和平移位置恢复到初始值。
void GLView::resetView()
{
    azimuth = -60.0f;
    elevation = 25.0f;
    zoom = 1.0f;
    panOffset = QPoint();
}

// 接收新模型并复位视角，安排在下一帧上传和显示。
void GLView::setModel(const Model &newModel)
{
    model = newModel;
    uploadPending = true;
    resetView();
    if (!initializationError.isEmpty())
        Log::error(tr("渲染错误：%1").arg(initializationError));
    else if (!isValid() && isVisible())
        Log::error(tr("渲染错误：无法创建 OpenGL 3.3 上下文。"));
    update();
}

// 在 OpenGL 上下文就绪后创建着色器，并配置顶点缓冲区。
void GLView::initializeGL()
{
    initializeOpenGLFunctions();
    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &GLView::releaseGL);
    glEnable(GL_DEPTH_TEST);

    initializationError.clear();
    program.reset(new QOpenGLShaderProgram);
    gridProgram.reset(new QOpenGLShaderProgram);
    if (!program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShader)
        || !program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShader)
        || !program->link()) {
        initializationError = tr("OpenGL 着色器初始化失败：%1").arg(program->log());
    } else if (!gridProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, gridVertexShader)
               || !gridProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, gridFragmentShader)
               || !gridProgram->link()) {
        initializationError = tr("网格着色器初始化失败：%1").arg(gridProgram->log());
    } else if (!vertexArray.create() || !vertexBuffer.create() || !gridArray.create()) {
        initializationError = tr("无法创建 OpenGL 顶点缓冲区。");
    }
    if (!initializationError.isEmpty()) {
        program.reset();
        Log::error(tr("渲染错误：%1").arg(initializationError));
        return;
    }

    // 一个顶点包含位置和法线。VAO 保存两项属性在顶点缓冲区中的位置。
    QOpenGLVertexArrayObject::Binder bindArray(&vertexArray);
    vertexBuffer.bind();
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex),
                          reinterpret_cast<const void *>(offsetof(ModelVertex, position)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex),
                          reinterpret_cast<const void *>(offsetof(ModelVertex, normal)));
    vertexBuffer.release();
    uploadPending = true;
}

// 根据相机和地面高度，在当前视口内绘制没有外边框的网格。
void GLView::drawGrid(const QMatrix4x4 &camera, float floorHeight, const QColor &background)
{
    gridProgram->bind();
    gridProgram->setUniformValue("worldFromClip", camera.inverted());
    gridProgram->setUniformValue("floorHeight", floorHeight);
    gridProgram->setUniformValue("background", QVector3D(background.redF(), background.greenF(), background.blueF()));
    QOpenGLVertexArrayObject::Binder bindGrid(&gridArray);
    glDepthMask(GL_FALSE);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glDepthMask(GL_TRUE);
    gridProgram->release();
}

// 绘制一帧画面：先画地面网格，再用当前视角绘制模型。
void GLView::paintGL()
{
    const QColor background = palette().color(QPalette::Window);
    glClearColor(background.redF(), background.greenF(), background.blueF(), 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!program)
        return;

    // 文件加载后只上传一次，转动视角时直接复用已有顶点。
    const bool hasModel = !model.vertices.isEmpty();
    if (hasModel && uploadPending) {
        uploadPending = false;
        const int bytes = int(model.vertices.size() * sizeof(ModelVertex));
        vertexBuffer.bind();
        vertexBuffer.allocate(model.vertices.constData(), bytes);
        vertexCount = vertexBuffer.size() == bytes ? int(model.vertices.size()) : 0;
        vertexBuffer.release();
        if (!vertexCount)
            Log::error(tr("渲染错误：模型顶点上传失败，请检查可用显存。"));
    }
    // 在显示坐标中居中和缩放。取包围盒的半对角线作取景半径，旋转后模型也能完整显示。
    const QVector3D halfSize = model.maximum * 0.5f - model.minimum * 0.5f;
    const QVector3D center = model.minimum * 0.5f + model.maximum * 0.5f;
    const float extent = hasModel ? qMax(halfSize.x(), qMax(halfSize.y(), halfSize.z())) : 1.0f;
    const float radius = (hasModel ? (halfSize / extent).length() * 1.08f : 2.5f) / zoom;
    const float aspect = float(width()) / qMax(1, height());
    const float halfWidth = radius * qMax(1.0f, aspect);
    const float halfHeight = radius * qMax(1.0f, 1.0f / aspect);
    QMatrix4x4 camera;
    // 将鼠标位移换算到屏幕的 [-1, 1] 范围。平移在投影后生效，拖动距离与缩放无关。
    camera.translate(2.0f * panOffset.x() / qMax(1, width()),
                     -2.0f * panOffset.y() / qMax(1, height()), 0.0f);
    camera.ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, 0.1f, 24.0f);
    const float yaw = qDegreesToRadians(azimuth);
    const float pitch = qDegreesToRadians(elevation);
    const QVector3D eye(std::cos(pitch) * std::cos(yaw), std::cos(pitch) * std::sin(yaw), std::sin(pitch));
    camera.lookAt(10.0f * eye, QVector3D(), QVector3D(0, 0, 1));

    drawGrid(camera, -halfSize.z() / extent, background);
    if (!hasModel || !vertexCount)
        return;

    program->bind();
    program->setUniformValue("center", center);
    program->setUniformValue("extent", extent);
    program->setUniformValue("camera", camera);
    QOpenGLVertexArrayObject::Binder bindArray(&vertexArray);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    program->release();
}

// 记住按下鼠标的位置，供下一次拖动计算位移。
void GLView::mousePressEvent(QMouseEvent *event)
{
    lastMouse = event->pos();
}

// 根据拖动距离调整视角，左键旋转，右键平移。
void GLView::mouseMoveEvent(QMouseEvent *event)
{
    const QPoint delta = event->pos() - lastMouse;
    lastMouse = event->pos();
    if (event->buttons() & Qt::RightButton) {
        panOffset += delta;
    } else if (event->buttons() & Qt::LeftButton) {
        azimuth = std::fmod(azimuth - delta.x() * 0.5f, 360.0f);
        elevation = qBound(-89.0f, elevation + delta.y() * 0.5f, 89.0f);
    } else {
        return;
    }
    update();
}

// 根据滚轮的方向和刻度调整缩放比例。
void GLView::wheelEvent(QWheelEvent *event)
{
    zoom = qBound(0.1f, zoom * std::pow(1.15f, event->angleDelta().y() / 120.0f), 20.0f);
    update();
    event->accept();
}

// 激活视口上下文并释放顶点缓冲、顶点数组和着色器。
void GLView::releaseGL()
{
    makeCurrent();
    vertexArray.destroy();
    vertexBuffer.destroy();
    gridArray.destroy();
    gridProgram.reset();
    program.reset();
    vertexCount = 0;
    doneCurrent();
}
