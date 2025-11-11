#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QMouseEvent>

#include "camera.h"

class CameraMouseController
{
public:
    CameraMouseController();
    bool getStatus() const;
    void setWidthAndHeight(int width, int height);
    void handleEvent(QEvent *event);
    void bind(Camera* c);

private:
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void wheelEvent(QWheelEvent *event);

    Qt::MouseButton press;
    int width, height;
    int lastX, lastY, currX, currY;
    float sensitivity;
    CameraPose curr, last;
    Camera* camera;
};

#endif // CAMERACONTROLLER_H
