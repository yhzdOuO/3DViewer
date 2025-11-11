#ifndef RENDER_H
#define RENDER_H

#include <qopenglfunctions_3_3_core.h>
#include <QOpenGLShaderProgram>

class Render
{
public:
    Render();
    void draw(const QOpenGLShaderProgram& shader, QOpenGLFunctions_3_3_Core* f);
};

#endif // RENDER_H
