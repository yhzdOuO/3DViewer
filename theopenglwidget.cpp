#include "theopenglwidget.h"

THEOpenGLWidget::THEOpenGLWidget(QWidget *parent)
    : QOpenGLWidget{parent}, camera(), object(), ground()
{
    camera.setWidthAndHeight(width(), height());
    connect(&timer, &QTimer::timeout, this, &THEOpenGLWidget::frameTimeOut);
    timer.start(16); // 大约 60 FPS
}

CameraViewer &THEOpenGLWidget::getCameraViewer()
{
    return camera;
}

SceneObject &THEOpenGLWidget::getSceneObject()
{
    return object;
}

bool THEOpenGLWidget::loadObject(QString &path)
{
    makeCurrent();
    bool success;
    if (path.endsWith(".ply")) {
        success = object.loadFromPLY(path);
    }
    else if (path.endsWith(".obj")) {
        success = object.loadFromOBJ(path);
    }
    else {
        success = false;
    }

    if (success) {
        success = success && object.uploadUnindexed(this);
    }
    doneCurrent();
    return success;
}

void THEOpenGLWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);

    phongShader.loadProgram();
    gridShader.loadProgram();
    simpleShader.loadProgram();
    flatShader.loadProgram();

    makeCurrent();
    float groundSize = 2.51f;
    QVector<float> verts = {
        -groundSize, -groundSize, 0,
        groundSize, -groundSize, 0,
        groundSize,  groundSize, 0,

        -groundSize, -groundSize, 0,
        groundSize,  groundSize, 0,
        -groundSize,  groundSize, 0,
    };
    ground.loadFromArray(verts);
    ground.upload(this);
    doneCurrent();
}

void THEOpenGLWidget::resizeGL(int w, int h)
{
    camera.setWidthAndHeight(w, h); //更新会有延迟！！！
    update(); // 这里更新只是发送了一个信号，会在下一轮才更新，会出现卡顿，应该这里直接重绘
}

void THEOpenGLWidget::paintGL()
{
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //glDisable(GL_CULL_FACE);
    flatShader.use();
    glBindVertexArray(object.getVAO());
    flatShader.setCommonUniform(camera, object, light);
    //glDrawElements(GL_TRIANGLES, object.getIndicesSize(), GL_UNSIGNED_INT, 0);
    glDrawArrays(GL_TRIANGLES, 0, object.getIndicesSize()); //count是数组中元素的个数=参与绘制的顶点数

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    // simpleShader.use();
    // glBindVertexArray(object.getVAO());
    // simpleShader.setCommonUniform(camera, object, light);
    // //glDrawElements(GL_TRIANGLES, object.getIndicesSize(), GL_UNSIGNED_INT, 0);
    // glDrawArrays(GL_TRIANGLES, 0, object.getIndicesSize()); //count是数组中元素的个数=参与绘制的顶点数
    // glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // 绘制透明物体
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    gridShader.use();
    glBindVertexArray(ground.getVAO());
    gridShader.setCommonUniform(camera, ground, light);
    glDrawElements(GL_TRIANGLES, ground.getIndicesSize(), GL_UNSIGNED_INT, 0);

    glDepthMask(GL_TRUE);
    // 绘制结束
    glBindVertexArray(0);
}

bool THEOpenGLWidget::event(QEvent *e)
{
    // 这里不更新
    camera.handleEvent(e);
    return QOpenGLWidget::event(e);
}

void THEOpenGLWidget::frameTimeOut()
{
    float dt = timer.interval();
    camera.timeElapse(dt);
    object.timeElapse(dt);
    update();
}
