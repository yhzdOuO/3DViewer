#include "modelOnDevice.h"

ModelOnDevice::ModelOnDevice()
    :model(nullptr),
    VAO(0),
    EBO(0),
    VBO{0, 0, 0, 0}
{

}

void ModelOnDevice::clean(QOpenGLFunctions_3_3_Core* f)
{
    f->glBindVertexArray(VAO);
    if (VAO != 0) {
        f->glDeleteVertexArrays(1, &VAO);
        VAO = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (VBO[i] != 0) {
            f->glDeleteBuffers(1, &VBO[i]);
            VBO[i] = 0;
        }
    }
    if (EBO != 0) {
        f->glDeleteBuffers(1, &EBO);
        EBO = 0;
    }
}

void ModelOnDevice::bind(Model *model)
{
    this->model = model;
}

void ModelOnDevice::upload(QOpenGLFunctions_3_3_Core* f)
{
    clean(f);
    f->glGenVertexArrays(1, &VAO); //需要防止重入
    f->glBindVertexArray(VAO);

    uploadAttribute(f, ATTR_POSITION, model->getFlattenVertices(), 3);
    uploadAttribute(f, ATTR_NORMAL, model->getFlattenVectorNormals(), 3);
    uploadAttribute(f, ATTR_FACE_NORMAL, model->getFlattenFaceNormals(), 3);
    uploadAttribute(f, ATTR_COLOR, model->getFlattenColors(), 3);
    uploadAttribute(f, ATTR_TEXCOORD, model->getFlattenTexcoord(), 2);
    uploadIndices(f, model->getFlattenIndices());

    f->glBindVertexArray(0);
}

void ModelOnDevice::uploadUnindexed(QOpenGLFunctions_3_3_Core* f)
{
    clean(f);
    f->glGenVertexArrays(1, &VAO); //需要防止重入
    f->glBindVertexArray(VAO);

    uploadAttribute(f, ATTR_POSITION, model->getUnindexedVertices(), 3);
    uploadAttribute(f, ATTR_NORMAL, model->getUnindexedVectorNormals(), 3);
    uploadAttribute(f, ATTR_FACE_NORMAL, model->getUnindexedFaceNormals(), 3);
    uploadAttribute(f, ATTR_COLOR, model->getUnindexedColors(), 3);
    uploadAttribute(f, ATTR_TEXCOORD, model->getUnindexedTexcoord(), 2);

    f->glBindVertexArray(0);
}

GLuint ModelOnDevice::getVAO() const
{
    return VAO;
}

GLuint ModelOnDevice::getEBO() const
{
    return EBO;
}

void ModelOnDevice::uploadAttribute(QOpenGLFunctions_3_3_Core *f, int location, const QVector<float>& data, int component)
{
    if(data.empty()) {
        f->glDisableVertexAttribArray(location);
        return;
    }
    f->glGenBuffers(1, &VBO[location]);
    f->glBindBuffer(GL_ARRAY_BUFFER, VBO[location]); // 将buffer绑定为当前操作的buffer
    f->glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.constData(), GL_STATIC_DRAW);
    f->glVertexAttribPointer(location, component, GL_FLOAT, GL_FALSE, component * sizeof(float), (void*)0);
    f->glEnableVertexAttribArray(location);
    f->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void ModelOnDevice::uploadIndices(QOpenGLFunctions_3_3_Core *f, const QVector<unsigned int>& data)
{
    f->glGenBuffers(1, &EBO);
    f->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    f->glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.size() * sizeof(unsigned int), data.constData(), GL_STATIC_DRAW);
    //f->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}


