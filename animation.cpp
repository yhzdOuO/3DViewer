#include "animation.h"

Animation::Animation() {}

bool Animation::getStatus()
{
    return isRunning;
}

void Animation::setAnimation(float totalTime)
{
    if (!isRunning) {
        this->totalTime = totalTime;
    }
}

void Animation::resetAnimation()
{
    if (!isRunning) {
        elapsedTime = 0;
    }
}

void Animation::startAnimation()
{
    if (!isRunning) {
        isRunning = true;
        elapsedTime = 0;
    }
}

float Animation::timeElapse(float t)
{
    elapsedTime += t;
    float x = elapsedTime / totalTime;
    if (x >= 1) {
        x = 1;
        isRunning = false;
    }
    return x;
}
