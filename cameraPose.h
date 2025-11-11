#ifndef CAMERAPOSE_H
#define CAMERAPOSE_H

#include <QVector3D>
#include <QMatrix4x4>

// 相机姿态
class CameraPose {
public:
    CameraPose();
    CameraPose(float yaw, float pitch, float distance, QVector3D center);

    QVector3D forward() const;
    QVector3D right() const;
    QVector3D up() const;
    QVector3D position() const;
    QMatrix4x4 getView() const;
    QMatrix4x4 getCameraCoordinate() const;

    float yaw;
    float pitch;
    float distance;
    QVector3D center;
};

#endif // CAMERAPOSE_H
