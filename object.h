#ifndef OBJECT_H
#define OBJECT_H

#include "objectAnimator.h"
#include "meshBuffer.h"
#include "mesh.h"

class Object
{
public:
    Object();

    Mesh& mesh();
    const Mesh& mesh() const;

    MeshBuffer& buffer();
    const MeshBuffer& buffer() const;

    ObjectAnimator& animator();
    const ObjectAnimator& animator() const;

    QMatrix4x4 getModelMatrix() const;
private:
    Mesh m_mesh;
    MeshBuffer m_buffer;
    ObjectAnimator m_animator;
    ObjectPose m_pose;
};

#endif // OBJECT_H
