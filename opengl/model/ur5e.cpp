#include "modelloader.h"
#include "model.h"

#include <QMatrix4x4>
#include <utility>

namespace {
struct Link {
    const char *name;
    QVector3D jointOrigin;
    float jointRoll;
    float displayAngle;
    QVector3D meshOrigin;
    float meshYaw;
    float meshRoll;
};

// UR 官方 ur5e/default_kinematics.yaml 和 visual_parameters.yaml。
// 位移单位为米，角度单位为度。displayAngle 为本应用选取的展示姿态。
const Link links[] = {
    {"base",     {},                      0,   0, {},                     180,  0},
    {"shoulder", {0, 0, 0.1625f},         0,   0, {},                     180,  0},
    {"upperarm", {},                     90, -90, {0, 0, 0.138f},         -90, 90},
    {"forearm",  {-0.425f, 0, 0},         0,  90, {0, 0, 0.007f},         -90, 90},
    {"wrist1",   {-0.3922f, 0, 0.1333f},  0, -90, {0, 0, -0.127f},          0, 90},
    {"wrist2",   {0, -0.0997f, 0},       90,   0, {0, 0, -0.0997f},         0,  0},
    {"wrist3",   {0, 0.0996f, 0},       -90,   0, {0, -0.0005f, -0.0989f},  0, 90}
};
}

bool ModelLoader::loadUr5e(Model &model, QString &error)
{
    Model assembled;
    QMatrix4x4 jointFrame;
    jointFrame.rotate(180, 0, 0, 1); // base_link 到 base_link_inertia
    for (const Link &link : links) {
        const QString file = QString::fromLatin1(link.name) + QStringLiteral(".stl");
        Model part;
        QString cause;
        if (!loadStl(QStringLiteral(":/robotmodel/stl/ur5e/") + file, part, cause)) {
            error = QStringLiteral("%1：%2").arg(file, cause);
            return false;
        }

        jointFrame.translate(link.jointOrigin);
        jointFrame.rotate(link.jointRoll, 1, 0, 0);
        jointFrame.rotate(link.displayAngle, 0, 0, 1);
        // 网格偏移只作用于当前零件，子关节从 jointFrame 继续累乘。
        QMatrix4x4 meshFrame = jointFrame;
        meshFrame.translate(link.meshOrigin);
        meshFrame.rotate(link.meshYaw, 0, 0, 1);
        meshFrame.rotate(link.meshRoll, 1, 0, 0);
        for (const ModelVertex &v : part.vertices)
            assembled.addVertex(meshFrame.map(v.position), meshFrame.mapVector(v.normal));
    }
    model = std::move(assembled);
    error.clear();
    return true;
}
