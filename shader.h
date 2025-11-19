#ifndef SHADER_H
#define SHADER_H

#include <QOpenGLShaderProgram>
#include <QMatrix4x4>

#include "cameraviewer.h"
#include "sceneObject.h"
#include "light.h"


class Shader
{
public:
    Shader();
    void use();
    virtual void loadProgram() = 0;
    virtual void setCommonUniform(const CameraViewer& camera, const SceneObject& object, const Light& light) = 0;
protected:
    QOpenGLShaderProgram program;
};

class PhongShader: public Shader
{
public:
    PhongShader();
    void loadProgram() override;
    void setCommonUniform(const CameraViewer& camera, const SceneObject& object, const Light& light) override;
};

class GridShader: public Shader
{
public:
    GridShader();
    void loadProgram() override;
    void setCommonUniform(const CameraViewer& camera, const SceneObject& object, const Light& light) override;
};

class FlatShader: public Shader
{
public:
    FlatShader();
    void loadProgram() override;
    void setCommonUniform(const CameraViewer& camera, const SceneObject& object, const Light& light) override;
};

class SimpleShader: public Shader
{
public:
    SimpleShader();
    void loadProgram() override;
    void setCommonUniform(const CameraViewer& camera, const SceneObject& object, const Light& light) override;
};

#endif // SHADER_H
