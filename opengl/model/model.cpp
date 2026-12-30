#include "model.h"

void Model::addVertex(const QVector3D &position, const QVector3D &normal)
{
    if (vertices.isEmpty())
        minimum = maximum = position;

    for (int axis = 0; axis < 3; ++axis) {
        minimum[axis] = qMin(minimum[axis], position[axis]);
        maximum[axis] = qMax(maximum[axis], position[axis]);
    }
    vertices.append({position, normal});
}
