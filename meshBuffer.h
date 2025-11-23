#ifndef MESHBUFFER_H
#define MESHBUFFER_H

#include <qopenglfunctions_3_3_core.h>

class MeshBuffer
{
public:
    MeshBuffer();
    GLuint getVAO() const;
    GLuint getEBO() const;
    GLuint getVBO(int index) const;
    bool getUnindex() const;
    void setVAO(GLuint newVAO);
    void setEBO(GLuint newEBO);
    void setVBO(int index, GLuint newVBO);
    void setUnindex(bool newUnindex);

private:
    GLuint VAO, EBO;
    GLuint VBO[5]; // V, VN, FN, C, UV
    bool unindex;
};

#endif // MESHBUFFER_H
