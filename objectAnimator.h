#ifndef OBJECTANIMATOR_H
#define OBJECTANIMATOR_H

#include <QMatrix4x4>
#include <QVector3D>

class ObjectPose {
public:
    float yaw, height;
    void setPose(const ObjectPose& pose) {
        yaw = pose.yaw;
        height = pose.height;
    }
    void setPose(float yaw, float height) {
        this->yaw = yaw;
        this->height = height;
    }
};

class ObjectAnimator
{
public:
    enum modelAnimationType {None, Hover, JumpAndRotate, Spin, Swing};
    ObjectAnimator();
    void setAnimation(modelAnimationType type);
    bool pause();
    void timeElapse(float dt);
    void bind(ObjectPose* pose);
private:
    /* 动画属性 */
    modelAnimationType type = None;
    float elapse = 0;
    bool isRunning = false;
    /* 位置属性 */
    ObjectPose* pose;

    void reset();
    float evaluateProgress(float t);
    float jump(float t, float T);
    float hover(float t, float T);
    float swing(float t, float T);
    float rotate(float t, float T);
};

#endif // OBJECTANIMATOR_H
