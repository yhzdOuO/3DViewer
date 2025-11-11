#ifndef CAMERAANIMATOR_H
#define CAMERAANIMATOR_H

#include "camera.h"

class CameraAnimator
{
public:
    CameraAnimator();
    bool getStatus();
    enum cameraAnimationType {reset, persUp, persDown, persForward, persBack ,persLeft, persRight};
    void setAnimation(cameraAnimationType type);
    void stopAnimation();
    void createAnimation(const CameraPose &src, const CameraPose& dist, float duration);
    void timeElapse(float dt);
    void bind(Camera* camera);

private:
    float evaluateProgress(float t);
    /* 时间属性 */
    bool isRunning;
    float currentTime, lastTime, duration, elapse;
    /* 动画属性 */
    float animationSpeed;
    // int flag;  // 动画改动的属性类型
    CameraPose delta, curr, src;
    Camera* camera;

};

#endif // CAMERAANIMATOR_H
