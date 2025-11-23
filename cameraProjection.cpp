#include "cameraProjection.h"

CameraProjection::CameraProjection() {
    verticalAngle = 45;
    aspectRatio = 1.0;
    nearPlane = 0.1;
    farPlane = 30;
}

void CameraProjection::setProjectionMode(ProjectionMode mode)
{
    this->mode = mode;
}

void CameraProjection::setVerticalAngle(float verticalAngle)
{
    this->verticalAngle = verticalAngle;
}

void CameraProjection::setAspectRatio(float aspectRatio)
{
    this->aspectRatio = aspectRatio;
}

void CameraProjection::setNearAndFar(float near, float far)
{
    nearPlane = near;
    farPlane = far;
}

QMatrix4x4 CameraProjection::getProjectionMatrix() const
{
    QMatrix4x4 projection;
    projection.perspective(verticalAngle, aspectRatio, nearPlane, farPlane);
    return projection;
}
