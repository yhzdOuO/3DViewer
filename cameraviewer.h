#ifndef CAMERAVIEWER_H
#define CAMERAVIEWER_H

#include "cameraanimator.h"
#include "cameracontroller.h"
#include "camera.h"

class CameraViewer
{
public:
    CameraViewer();
    void setWidthAndHeight(int w, int h);
    QMatrix4x4 getView() const;
    QMatrix4x4 getProjection() const;
    void handleEvent(QEvent *event);
    void setAnimation(enum CameraAnimator::cameraAnimationType at);
    void timeElapse(float t);

private:
    Camera camera;
    CameraAnimator animator;
    CameraMouseController mouse;
    enum CurrentController{None, Animator, Mouse} cc;
};

#endif // CAMERAVIEWER_H
