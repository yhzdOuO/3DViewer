#include "objectAnimator.h"

ObjectAnimator::ObjectAnimator() :
    type(None),
    elapse(0),
    pose(nullptr){}


void ObjectAnimator::setAnimation(modelAnimationType type)
{
    if (type == None) isRunning = false;
    else isRunning = true;
    this->type = type;
    reset();
}

bool ObjectAnimator::pause()
{
    isRunning = !isRunning;
    return isRunning;
}

void ObjectAnimator::timeElapse(float dt)
{
    if (type == None || isRunning == false) {
        return;
    }

    elapse += dt;
    ObjectPose pose;
    if (type == Hover) {
        pose.height = 0.2 * ((2 * hover(elapse, 6000) - 1) + 1);
    }
    else if (type == JumpAndRotate) {
        pose.height = 0.3 * jump(elapse, 3000);
        pose.yaw = 360 * rotate(elapse, 3000);
    }
    else if (type == Spin) {
        pose.yaw = 360 * rotate(elapse, 6000);
        //qDebug() << pose.yaw;
    }
    else if (type == Swing) {
        pose.yaw = 60 * (2 * swing(elapse, 6000) - 1);
        //qDebug() << pose.yaw;
    }
    else {
        qDebug() << "unkown model animation type.";
    }
    this->pose->setPose(pose);
}

void ObjectAnimator::bind(ObjectPose *pose)
{
    this->pose = pose;
}

void ObjectAnimator::reset()
{
    elapse = 0;
    this->pose->setPose(0, 0);
}

float ObjectAnimator::evaluateProgress(float t)
{
    float animationSpeed = 1;
    float x;
    t = t - floor(t);

    if (t < 0.25) {
        x = 1 - qPow(1 - 4 * t, animationSpeed);
    }
    else if (t < 0.5) {
        x = 1 - qPow(4 * t - 1, animationSpeed);
    }
    else if (t < 0.75) {
        x = qPow(3 - 4 * t, animationSpeed) - 1;
    }
    else{
        x = qPow(4 * t - 3, animationSpeed) - 1;
    }

    return x;
}

/* 以下均输出[0, 1] */
float ObjectAnimator::jump(float t, float T)
{
    t = t / T - floor(t / T); // t mod T
    return 4 * t * (1 - t);
}

float ObjectAnimator::hover(float t, float T)
{
    return (qSin(2 * M_PI * t / T) + 1) / 2;
}

float ObjectAnimator::swing(float t, float T)
{
    return (qSin(2 * M_PI * t / T) + 1) / 2;
}

float ObjectAnimator::rotate(float t, float T)
{
    t = t / T - floor(t / T); // 占一个周期的比例
    return t;
}
