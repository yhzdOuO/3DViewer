#include "camera.h"

Camera::Camera()
    :animator(&pose),
    mouse(&pose)
{
    animator.setAnimation(CameraAnimator::AnimationType::Reset, 0);
}

void Camera::handleEvent(QEvent *event)
{
    if (!animator.isRunning()) {
        mouse.handleEvent(event);
    }
}

void Camera::setAnimation(CameraAnimator::AnimationType animationType)
{
    animator.setAnimation(animationType, 750);
}

void Camera::timeElapse(int t)
{
    animator.updateTime(t);
}

void Camera::setViewportSize(int width, int height)
{
    mouse.setViewportSize(width, height);
    Projection.setAspectRatio(1.0 * width / height);
}

QMatrix4x4 Camera::getViewMatrix() const
{
    return pose.getViewMatrix();
}

QMatrix4x4 Camera::getProjectionMatrix() const
{
    return Projection.getProjectionMatrix();
}
