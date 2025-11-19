#ifndef MODELONDEVICE_H
#define MODELONDEVICE_H

#include <qopenglfunctions_3_3_core.h>

#include "model.h"

class ModelOnDevice
{
public:
    ModelOnDevice();
    void clean(QOpenGLFunctions_3_3_Core* f);
    void bind(Model* model);
    void upload(QOpenGLFunctions_3_3_Core* f);
    void uploadUnindexed(QOpenGLFunctions_3_3_Core *f);
    GLuint getVAO() const;
    GLuint getEBO() const;

private:
    enum AttributeLocation {
        ATTR_POSITION = 0,
        ATTR_NORMAL = 1,
        ATTR_FACE_NORMAL = 2,
        ATTR_COLOR = 3,
        ATTR_TEXCOORD = 4
    };
    void uploadAttribute(QOpenGLFunctions_3_3_Core* f, int location, const QVector<float>& data, int component);
    void uploadIndices(QOpenGLFunctions_3_3_Core* f, const QVector<unsigned int>& data);
    Model* model;
    GLuint VAO, EBO;
    GLuint VBO[5]; // V, VN, FN, C, UV
};

#endif // MODELONDEVICE_H
