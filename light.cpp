#include "light.h"

Light::Light()
    :pose(0, M_PI / 2, 10, QVector3D(0, 0, 0)),
    intensity(1, 1, 1)
{

}

QVector3D Light::getPosition() const
{
    return pose.position();
}

QVector3D Light::getDirection() const
{
    return pose.forward();
}

QVector3D Light::getIntensity() const
{
    return intensity;
}
