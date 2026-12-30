#include "modelloader.h"
#include "model.h"

#include <QDataStream>
#include <QFile>
#include <limits>

namespace {
QVector3D readVector(QDataStream &stream)
{
    float x = 0, y = 0, z = 0;
    stream >> x >> y >> z;
    return {x, y, z};
}

bool isFinite(const QVector3D &v)
{
    return qIsFinite(v.x()) && qIsFinite(v.y()) && qIsFinite(v.z());
}
}

bool ModelLoader::loadStl(const QString &path, Model &model, QString &error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        error = file.errorString();
        return false;
    }

    // 二进制 STL：80 字节文件头 + 4 字节面数，每个三角形固定占 50 字节。
    QDataStream stream(&file);
    stream.setByteOrder(QDataStream::LittleEndian);
    stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
    file.seek(80);
    quint32 faceCount = 0;
    stream >> faceCount;
    if (stream.status() != QDataStream::Ok || file.size() != 84 + qint64(faceCount) * 50) {
        error = QStringLiteral("文件不是完整的二进制 STL。请检查文件或重新导出为二进制 STL。");
        return false;
    }
    if (faceCount == 0 || faceCount > std::numeric_limits<int>::max() / (3 * sizeof(ModelVertex))) {
        error = QStringLiteral("三角形数量为零或超出了单个顶点缓冲区的容量。");
        return false;
    }

    Model loaded;
    loaded.vertices.reserve(int(faceCount) * 3);
    for (quint32 i = 0; i < faceCount; ++i) {
        QVector3D normal = readVector(stream);
        const QVector3D a = readVector(stream);
        const QVector3D b = readVector(stream);
        const QVector3D c = readVector(stream);
        quint16 attribute = 0;
        stream >> attribute;
        if (stream.status() != QDataStream::Ok || !isFinite(a) || !isFinite(b) || !isFinite(c)) {
            error = QStringLiteral("第 %1 个三角形的顶点数据无效。").arg(i + 1);
            return false;
        }
        if (!isFinite(normal) || normal.isNull())
            normal = QVector3D::normal(a, b, c);
        loaded.addVertex(a, normal);
        loaded.addVertex(b, normal);
        loaded.addVertex(c, normal);
    }
    if (loaded.minimum == loaded.maximum) {
        error = QStringLiteral("模型没有可显示的尺寸。");
        return false;
    }
    model = std::move(loaded);
    error.clear();
    return true;
}
