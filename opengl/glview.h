#ifndef GLVIEW_H
#define GLVIEW_H

#include "model.h"
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <memory>

class QOpenGLShaderProgram;

// 三维视口，负责绘制模型和处理鼠标视角。
class GLView : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit GLView(QWidget *parent = nullptr);
    ~GLView() override;
    void setModel(const Model &model);

signals:
    void renderError(const QString &message);

protected:
    void initializeGL() override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void drawGrid(const QMatrix4x4 &camera, float floorHeight, const QColor &background);
    void resetView();
    void releaseGL();

    Model model;
    bool uploadPending = false;
    int vertexCount = 0;
    QOpenGLVertexArrayObject vertexArray;
    QOpenGLBuffer vertexBuffer;
    QOpenGLVertexArrayObject gridArray;
    std::unique_ptr<QOpenGLShaderProgram> gridProgram;
    std::unique_ptr<QOpenGLShaderProgram> program;
    QString initializationError;

    QPoint lastMouse;
    QPoint panOffset;  // 模型相对视口中心的偏移，单位为 Qt 逻辑像素。
    float azimuth = 0;
    float elevation = 0;
    float zoom = 1;
};

#endif // GLVIEW_H
