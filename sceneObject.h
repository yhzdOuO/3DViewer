#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H

#include "modelAnimator.h"
#include "modelOnDevice.h"

class SceneObject
{
public:
    SceneObject();
    /* model */
    bool loadFromPLY(QString& path);
    bool loadFromOBJ(QString& path);
    bool loadFromArray(QVector<float> v);
    /* device */
    bool upload(QOpenGLFunctions_3_3_Core* f);
    bool uploadUnindexed(QOpenGLFunctions_3_3_Core *f);
    GLuint getVAO() const;
    GLuint getEBO() const;
    GLuint getIndicesSize() const;
    /* animator */
    void setAnimation(ModelAnimator::modelAnimationType type);
    void timeElapse(float dt);
    /* position */
    QMatrix4x4 getModel() const;
private:
    Model model;
    ModelOnDevice modelOnDevice;
    ModelAnimator modelAnimator;
    /* 位置属性 */
    ModelPose pose;
    enum Controller {None, Animator} controller;
};

#endif // SCENEOBJECT_H
