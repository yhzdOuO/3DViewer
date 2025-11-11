#include "shader.h"

Shader::Shader() {}

void Shader::use()
{
    program.bind();
}

PhongShader::PhongShader() {}

void PhongShader::loadProgram()
{
    program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/phongShaders/phong.vert");
    program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/phongShaders/phong.frag");
    program.link();
    bool success = program.link();
    if (!success)
        qDebug() << "Error: " << program.log();
}

void PhongShader::setCommonUniform(const CameraViewer &camera, const SceneObject &object, const Light &light)
{
    QMatrix4x4 model = object.getModel();
    QMatrix4x4 view = camera.getView();
    QMatrix4x4 projection = camera.getProjection();

    QMatrix4x4 modelView = view * model;
    QMatrix4x4 MVP = projection * modelView;
    program.setUniformValue("modelViewMatrix", modelView);
    program.setUniformValue("normalMatrix", modelView.normalMatrix());
    program.setUniformValue("MVP", MVP);

    program.setUniformValue("lightIdensity", light.getIntensity());
    program.setUniformValue("eyeLightPosition", view.map(light.getPosition())); // 光源变为eye space
    // 应该从物体中来
    program.setUniformValue("ka", QVector3D(0.2f, 0.2f, 0.2f));
    program.setUniformValue("kd", QVector3D(0.8f, 0.8f, 0.8f));
    program.setUniformValue("ks", QVector3D(0.2f, 0.2f, 0.2f));
    program.setUniformValue("shininess", 16);
}

GridShader::GridShader() {}

void GridShader::loadProgram()
{
    program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/gridShaders/grid.vert");
    program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/gridShaders/grid.frag");
    program.link();
    bool success = program.link();
    if (!success)
        qDebug() << "Error: " << program.log();
}

void GridShader::setCommonUniform(const CameraViewer &camera, const SceneObject &object, const Light &light)
{
    QMatrix4x4 model = object.getModel();
    QMatrix4x4 view = camera.getView();
    QMatrix4x4 projection = camera.getProjection();
    QMatrix4x4 MVP = projection * model * view;
    program.setUniformValue("modelMatrix", model);
    program.setUniformValue("MVP", MVP);
}
