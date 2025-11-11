#ifndef CAMERA_H
#define CAMERA_H

#include <QVector3D>
#include <QMatrix4x4>
#include <QMouseEvent>
#include <QtMath>

#include "cameraPose.h"

#define defaultDistance 3

// typedef const CameraPose& (*SETFUN)(void);
// typedef void (*GETFUN) (const CameraPose&);

class Camera
{
public:
    Camera();
    /* 操作width和height */
    void setAspectRatio(float aspectRatio);
    /* 操作pose */
    void setPose(const CameraPose& pose);
    const CameraPose& getPose() const;
    /* 相机矩阵 */
    QMatrix4x4 getView() const;
    QMatrix4x4 getProjection() const;

private:
    /* 相机位置姿态属性 */
    CameraPose pose;
    /* 相机属性 */
    float verticalAngle, aspectRatio, nearPlane, farPlane;
};

#endif // CAMERA_H
