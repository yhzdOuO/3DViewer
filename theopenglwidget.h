#ifndef THEOPENGLWIDGET_H
#define THEOPENGLWIDGET_H

#include <QWidget>
#include <QOpenGLWidget>
#include <qopenglfunctions_3_3_core.h>
#include <QOpenGLShaderProgram>
#include <QMouseEvent>
#include <QTimer>

#include "camera.h"
#include "object.h"
#include "meshLoader.h"
#include "light.h"
#include "shader.h"

class THEOpenGLWidget : public QOpenGLWidget, public QOpenGLFunctions_3_3_Core
{
    Q_OBJECT
public:
    explicit THEOpenGLWidget(QWidget *parent = nullptr);
    Camera& getCameraViewer();
    Object& getSceneObject();

    bool loadObject(QString& path);

protected:
    void initializeGL();
    void resizeGL(int w, int h);
    void paintGL();
    bool event(QEvent *e);

private:
    void frameTimeOut();

private:
    QOpenGLShaderProgram shaderProgram;

    QTimer timer;
    MeshLoader loader;

    Camera camera;
    Object object, ground;
    Light light;
    PhongShader phongShader;
    GridShader gridShader;
    SimpleShader simpleShader;
    FlatShader flatShader;

signals:
};

#endif // THEOPENGLWIDGET_H
