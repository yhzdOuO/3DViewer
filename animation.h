#ifndef ANIMATION_H
#define ANIMATION_H

class Animation
{
public:
    Animation();
    bool getStatus();

    void setAnimation(float totalTime);
    void resetAnimation();
    void startAnimation();
    float timeElapse(float t);

private:
    bool isRunning;
    float speed, totalTime, elapsedTime;
};

#endif // ANIMATION_H
