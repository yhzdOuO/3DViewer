#ifndef MODELANIMATOR_H
#define MODELANIMATOR_H

#include <QMatrix4x4>
#include <QVector3D>

class ModelPose {
public:
    float yaw, height;
    void setPose(const ModelPose& pose) {
        yaw = pose.yaw;
        height = pose.height;
    }
    void setPose(float yaw, float height) {
        this->yaw = yaw;
        this->height = height;
    }
};

class ModelAnimator
{
public:
    enum modelAnimationType {None, Hover, JumpAndRotate, Spin, Swing};
    ModelAnimator();
    void setAnimation(modelAnimationType type);
    void timeElapse(float dt);
    void bind(ModelPose* pose);
private:
    /* 动画属性 */
    modelAnimationType type;
    float elapse;
    /* 位置属性 */
    ModelPose* pose;

    void reset();
    float evaluateProgress(float t);
    float jump(float t, float T);
    float hover(float t, float T);
    float swing(float t, float T);
    float rotate(float t, float T);
};

#endif // MODELANIMATOR_H
