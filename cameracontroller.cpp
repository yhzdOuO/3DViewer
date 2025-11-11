#include "cameracontroller.h"

CameraMouseController::CameraMouseController()
    :press(Qt::NoButton),
    width(0), height(0),
    sensitivity(1),
    camera(nullptr)
{

}

bool CameraMouseController::getStatus() const
{
    return press != Qt::NoButton;
}

void CameraMouseController::setWidthAndHeight(int width, int height)
{
    this->width = width;
    this->height = height;
}

void CameraMouseController::handleEvent(QEvent *event)
{
    switch (event->type()) {
    case QEvent::MouseButtonPress:
        mousePressEvent(static_cast<QMouseEvent*>(event));
        break;
    case QEvent::MouseButtonRelease:
        mouseReleaseEvent(static_cast<QMouseEvent*>(event));
        break;
    case QEvent::MouseMove:
        mouseMoveEvent(static_cast<QMouseEvent*>(event));
        break;
    case QEvent::Wheel:
        wheelEvent(static_cast<QWheelEvent*>(event));
        break;
    default:
        break;
    }
}

void CameraMouseController::mousePressEvent(QMouseEvent *event)
{
    press = event->button();
    if (press == Qt::LeftButton || press == Qt::RightButton) {
        lastX = event->pos().x();
        lastY = event->pos().y();
        curr = camera->getPose();
        last = curr;
    }
}

void CameraMouseController::mouseReleaseEvent(QMouseEvent *event)
{
    press = Qt::NoButton;
}

void CameraMouseController::mouseMoveEvent(QMouseEvent *event)
{
    if (press != Qt::LeftButton && press != Qt::RightButton) {
        return;
    }

    float dx, dy;

    currX = event->pos().x();
    currY = event->pos().y();

    // 鼠标在屏幕上的位移向量
    dx = 1.0 * (currX - lastX) / width;
    dy = -1.0 *  (currY - lastY) / height;

    if (press == Qt::LeftButton) {
        float baseSpeed = 4;
        // camera反向运动
        curr.yaw = last.yaw + baseSpeed * sensitivity * (-dx) ;
        curr.pitch = last.pitch + baseSpeed * sensitivity * (-dy);

        curr.yaw -= floor(curr.yaw / (2 * M_PI)) * (2 * M_PI);
        curr.pitch = qBound(-M_PI / 2, curr.pitch, M_PI / 2);
    }
    else if (press == Qt::RightButton) {
        float baseSpeed = 3;
        // camera反向运动
        QVector3D movementInScreen = {-dx, -dy, 0};
        curr.center = last.center + baseSpeed * sensitivity * last.getCameraCoordinate().map(movementInScreen); //curr->last
    }
    camera->setPose(curr);
}

void CameraMouseController::wheelEvent(QWheelEvent *event)
{
    float baseSpeed = -2e-3;
    curr = camera->getPose();
    curr.distance = curr.distance + baseSpeed * sensitivity * event->angleDelta().y(); //last->curr
    if (curr.distance < 0) {
        curr.distance = 0;
    }
    camera->setPose(curr);
}

void CameraMouseController::bind(Camera *c)
{
    camera = c;
}
