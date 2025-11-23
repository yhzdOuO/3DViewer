#include "meshBuffer.h"

MeshBuffer::MeshBuffer()
    :VAO(0),
    EBO(0),
    VBO{0, 0, 0, 0}
{}

bool MeshBuffer::getUnindex() const
{
    return unindex;
}

GLuint MeshBuffer::getVAO() const
{
    return VAO;
}

GLuint MeshBuffer::getEBO() const
{
    return EBO;
}

GLuint MeshBuffer::getVBO(int index) const
{
    return VBO[index];
}

void MeshBuffer::setVAO(GLuint newVAO)
{
    VAO = newVAO;
}

void MeshBuffer::setEBO(GLuint newEBO)
{
    EBO = newEBO;
}

void MeshBuffer::setVBO(int index, GLuint newVBO)
{
    if (index >=0 && index < 5) {
        VBO[index] = newVBO;
    }
}

void MeshBuffer::setUnindex(bool newUnindex)
{
    unindex = newUnindex;
}


