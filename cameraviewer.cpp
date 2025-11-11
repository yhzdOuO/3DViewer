#include "cameraviewer.h"

CameraViewer::CameraViewer() {
    animator.bind(&camera);
    mouse.bind(&camera);
}

void CameraViewer::handleEvent(QEvent *event)
{
    if (!animator.getStatus()) {
        mouse.handleEvent(event);
    }
}

void CameraViewer::setAnimation(CameraAnimator::cameraAnimationType at)
{
    animator.setAnimation(at);
}

void CameraViewer::timeElapse(float t)
{
    animator.timeElapse(t);
}

void CameraViewer::setWidthAndHeight(int w, int h)
{
    mouse.setWidthAndHeight(w, h);
    camera.setAspectRatio(1.0 * w / h);
}

QMatrix4x4 CameraViewer::getView() const
{
    return camera.getView();
}

QMatrix4x4 CameraViewer::getProjection() const
{
    return camera.getProjection();
}
