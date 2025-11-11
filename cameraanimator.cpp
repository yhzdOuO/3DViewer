#include "cameraanimator.h"

CameraAnimator::CameraAnimator()
    : isRunning(false),
    currentTime(0),
    lastTime(0),
    duration(0),
    elapse(0),
    animationSpeed(3),
    camera(nullptr)
{

}

bool CameraAnimator::getStatus()
{
    return isRunning;
}

void CameraAnimator::setAnimation(cameraAnimationType type)
{
    const CameraPose& src = camera->getPose();
    CameraPose dist = src;
    switch (type) {
    case reset:
        dist.yaw = 0;
        dist.pitch = M_PI / 8;
        dist.distance = 2.5;
        dist.center = QVector3D(0, 0, 0.5);
        break;
    case persUp:
        dist.yaw = 0;
        dist.pitch = M_PI / 2;
        break;
    case persDown:
        dist.yaw = 0;
        dist.pitch = -M_PI / 2;
        break;
    case persLeft:
        dist.yaw = M_PI * 3 / 2;
        dist.pitch = 0;
        break;
    case persRight:
        dist.yaw = M_PI / 2;
        dist.pitch = 0;
        break;
    case persForward:
        dist.yaw = 0;
        dist.pitch = 0;
        break;
    case persBack:
        dist.yaw = M_PI;
        dist.pitch = 0;
        break;
    default:
        break;
    }
    createAnimation(src, dist, 750);
}

void CameraAnimator::createAnimation(const CameraPose &src, const CameraPose &dist, float duration)
{
    this->src  = src;
    this->delta = dist;
    this->duration = duration;
    elapse = 0;
    isRunning = true;

    curr = src;
    this->delta.yaw = dist.yaw - src.yaw;
    this->delta.pitch = dist.pitch - src.pitch;
    this->delta.distance = dist.distance - src.distance;
    this->delta.center = dist.center - src.center;
}

void CameraAnimator::stopAnimation()
{
    isRunning = false;
}

void CameraAnimator::timeElapse(float dt)
{
    if (!isRunning) return;

    elapse += dt;
    if (elapse >= duration) {
        isRunning = false;
        return;
    }

    float progress = evaluateProgress(elapse / duration);

    curr.yaw = src.yaw + delta.yaw * progress;
    curr.pitch = src.pitch + delta.pitch * progress;
    curr.distance = src.distance + delta.distance * progress;
    curr.center = src.center + delta.center  * progress;

    camera->setPose(curr);
}

void CameraAnimator::bind(Camera *camera)
{
    this->camera = camera;
}

float CameraAnimator::evaluateProgress(float t)
{
    float x;
    if (t <= 0) {
        x = 0;
    }
    else if (t < 0.5) {
        x = qPow(2 * t, animationSpeed) / 2;
    }
    else if (t < 1) {
        x = 1 - qPow(2 * (1 - t), animationSpeed) / 2;
    }
    else {
        x = 1;
    }
    return x;
}
