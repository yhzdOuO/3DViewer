#include "object.h"

Object::Object() :
    m_mesh(),
    m_buffer(),
    m_animator(),
    m_pose{0, 0}
{
    m_animator.bind(&m_pose);
}

Mesh &Object::mesh()
{
    return m_mesh;
}

const Mesh &Object::mesh() const
{
    return m_mesh;
}

MeshBuffer &Object::buffer()
{
    return m_buffer;
}

const MeshBuffer &Object::buffer() const
{
    return m_buffer;
}

ObjectAnimator &Object::animator()
{
    return m_animator;
}

const ObjectAnimator &Object::animator() const
{
    return m_animator;
}

QMatrix4x4 Object::getModelMatrix() const
{
    QMatrix4x4 model;
    model.translate(QVector3D(0, 0, m_pose.height));

    QVector3D axis = {0, 0, 1};
    model.rotate(m_pose.yaw, axis);

    return model;
}
