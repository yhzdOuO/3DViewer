#ifndef MESHLOADER_H
#define MESHLOADER_H

#include <qopenglfunctions_3_3_core.h>
#include "object.h"

class MeshLoader
{
public:
    MeshLoader(QOpenGLFunctions_3_3_Core* functions);
    void upload(Object &obj, bool unindex);

private:
    void clean(MeshBuffer &meshBuffer);
    void uploadAttribute(MeshBuffer &meshBuffer, int location, const QVector<float>& data, int component);
    void uploadIndices(MeshBuffer &meshBuffer, const QVector<unsigned int>& data);
    QVector<float> flattenMatrix(const Eigen::MatrixXf &matrix);
    QVector<unsigned int> flattenMatrix(const Eigen::MatrixXi &matrix);
    QVector<float> unindexVertices(const Eigen::MatrixXf &vectors, const Eigen::MatrixXi &indices) const;
    QVector<float> unindexFaces(const Eigen::MatrixXf &faces, const Eigen::MatrixXi &indices) const;

private:
    enum AttributeLocation {
        ATTR_POSITION = 0,
        ATTR_NORMAL = 1,
        ATTR_FACE_NORMAL = 2,
        ATTR_COLOR = 3,
        ATTR_TEXCOORD = 4
    };
    QOpenGLFunctions_3_3_Core* functions;
};

#endif // MESHLOADER_H
