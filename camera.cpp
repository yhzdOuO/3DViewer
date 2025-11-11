#include "camera.h"

Camera::Camera(): pose(0, M_PI / 8, 2.5, QVector3D(0, 0, 0.5)){
    verticalAngle = 45;
    aspectRatio = 1.0;
    nearPlane = 0.1;
    farPlane = 30;
}

void Camera::setAspectRatio(float aspectRatio)
{
    this->aspectRatio = aspectRatio;
}

QMatrix4x4 Camera::getView() const
{
    return pose.getView();
}

QMatrix4x4 Camera::getProjection() const
{
    QMatrix4x4 projection;
    projection.perspective(verticalAngle, aspectRatio, nearPlane, farPlane);
    return projection;
}

void Camera::setPose(const CameraPose &pose)
{
    this->pose = pose;
}

const CameraPose &Camera::getPose() const
{
    return pose;
}
