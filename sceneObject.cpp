#include "sceneObject.h"

SceneObject::SceneObject() :
    model(),
    modelOnDevice(),
    modelAnimator(),
    pose{0, 0},
    controller(None)
{
    modelAnimator.bind(&pose);
    modelOnDevice.bind(&model);
}

bool SceneObject::loadFromPLY(QString &path)
{
    return model.loadFromPLY(path);
}

bool SceneObject::loadFromOBJ(QString &path)
{
    return model.loadFromOBJ(path);
}

bool SceneObject::loadFromArray(QVector<float> v)
{
    return model.loadFromArray(v);
}

bool SceneObject::upload(QOpenGLFunctions_3_3_Core *f)
{
    modelOnDevice.upload(f);
    return true;
}

bool SceneObject::uploadUnindexed(QOpenGLFunctions_3_3_Core *f)
{
    modelOnDevice.uploadUnindexed(f);
    return true;
}

GLuint SceneObject::getVAO() const
{
    return modelOnDevice.getVAO();
}

GLuint SceneObject::getEBO() const
{
    return modelOnDevice.getEBO();
}

GLuint SceneObject::getIndicesSize() const
{
    return model.getIndices().size();
}

void SceneObject::setAnimation(ModelAnimator::modelAnimationType type)
{
    modelAnimator.setAnimation(type);
}

void SceneObject::timeElapse(float dt)
{
    modelAnimator.timeElapse(dt);
}

QMatrix4x4 SceneObject::getModel() const
{
    QMatrix4x4 model;
    model.translate(QVector3D(0, 0, pose.height));

    QVector3D axis = {0, 0, 1};
    model.rotate(pose.yaw, axis);

    return model;
}
