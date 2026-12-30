#ifndef MODEL_H
#define MODEL_H

#include <QVector>
#include <QVector3D>

struct ModelVertex
{
    QVector3D position;
    QVector3D normal;
};

// 每三个顶点画一个三角形。保留 STL 原坐标，视口利用包围盒自动取景。
struct Model
{
    QVector<ModelVertex> vertices;
    QVector3D minimum;
    QVector3D maximum;

    void addVertex(const QVector3D &position, const QVector3D &normal);
};

#endif // MODEL_H
