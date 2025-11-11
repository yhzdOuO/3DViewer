#ifndef LIGHT_H
#define LIGHT_H

#include <QVector3D>
#include "CameraPose.h"

class Light
{
public:
    Light();
    QVector3D getPosition() const;
    QVector3D getDirection() const;
    QVector3D getIntensity() const;
private:
    CameraPose pose;
    QVector3D intensity;
};

#endif // LIGHT_H
