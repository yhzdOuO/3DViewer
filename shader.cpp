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

void PhongShader::setCommonUniform(const Camera &camera, const Object &object, const Light &light)
{
    QMatrix4x4 model = object.getModelMatrix();
    QMatrix4x4 view = camera.getViewMatrix();
    QMatrix4x4 projection = camera.getProjectionMatrix();

    QMatrix4x4 modelView = view * model;
    QMatrix4x4 MVP = projection * modelView;
    program.setUniformValue("modelViewMatrix", modelView);
    program.setUniformValue("normalMatrix", modelView.normalMatrix());
    program.setUniformValue("MVP", MVP);

    program.setUniformValue("lightIdensity", light.getIntensity());
    program.setUniformValue("eyeLightPosition", view.map(light.getPosition())); // 光源变为eye space
    // 应该从物体中来
    program.setUniformValue("ka", QVector3D(0.2f, 0.2f, 0.2f));    // 基础亮度
    program.setUniformValue("kd", QVector3D(0.85f, 0.85f, 0.85f)); // 物体颜色
    program.setUniformValue("ks", QVector3D(0.5f, 0.5f, 0.5f));   // 高光强度
    program.setUniformValue("shininess", 32.0f);                  // 高光锐利度，确保是浮点数！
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

void GridShader::setCommonUniform(const Camera &camera, const Object &object, const Light &light)
{
    QMatrix4x4 model = object.getModelMatrix();
    QMatrix4x4 view = camera.getViewMatrix();
    QMatrix4x4 projection = camera.getProjectionMatrix();
    QMatrix4x4 MVP = projection * model * view;
    program.setUniformValue("modelMatrix", model);
    program.setUniformValue("MVP", MVP);
}

FlatShader::FlatShader()
{

}

void FlatShader::loadProgram()
{
    program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/flatShaders/flat.vert");
    program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/flatShaders/flat.frag");
    program.link();
    bool success = program.link();
    if (!success)
        qDebug() << "Error: " << program.log();
}

void FlatShader::setCommonUniform(const Camera &camera, const Object &object, const Light &light)
{
    QMatrix4x4 model = object.getModelMatrix();
    QMatrix4x4 view = camera.getViewMatrix();
    QMatrix4x4 projection = camera.getProjectionMatrix();

    QMatrix4x4 modelView = view * model;
    QMatrix4x4 MVP = projection * modelView;
    program.setUniformValue("modelViewMatrix", modelView);
    program.setUniformValue("normalMatrix", modelView.normalMatrix());
    program.setUniformValue("MVP", MVP);

    program.setUniformValue("lightIdensity", light.getIntensity());
    program.setUniformValue("eyeLightPosition", view.map(light.getPosition())); // 光源变为eye space
    // 应该从物体中来
    program.setUniformValue("ka", QVector3D(0.2f, 0.2f, 0.2f));    // 基础亮度
    program.setUniformValue("kd", QVector3D(0.85f, 0.85f, 0.85f)); // 物体颜色
    program.setUniformValue("ks", QVector3D(0.1f, 0.1f, 0.1f));   // 高光强度
    program.setUniformValue("shininess", 16.0f);                  // 高光锐利度，确保是浮点数！
}

SimpleShader::SimpleShader()
{

}

void SimpleShader::loadProgram()
{
    program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/simpleShaders/shader.vert");
    program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/simpleShaders/shader.frag");
    program.link();
    bool success = program.link();
    if (!success)
        qDebug() << "Error: " << program.log();
}

void SimpleShader::setCommonUniform(const Camera &camera, const Object &object, const Light &light)
{
    QMatrix4x4 model = object.getModelMatrix();
    QMatrix4x4 view = camera.getViewMatrix();
    QMatrix4x4 projection = camera.getProjectionMatrix();

    QMatrix4x4 modelView = view * model;
    QMatrix4x4 MVP = projection * modelView;
    program.setUniformValue("MVP", MVP);
}
