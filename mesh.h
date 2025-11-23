#ifndef MESH_H
#define MESH_H

#include <QVector>
#include <QVector3D>
#include <igl/readOBJ.h>
#include <igl/readPLY.h>
#include <igl/per_face_normals.h>
#include <igl/per_vertex_normals.h>

class Mesh {
public:
    Mesh();

    // 数据
    const Eigen::MatrixXf& getVertices() const;
    const Eigen::MatrixXf& getColors()   const;
    const Eigen::MatrixXf& getVectorNormals() const;
    const Eigen::MatrixXf& getFaceNormals() const;
    const Eigen::MatrixXf& getTexcoord()  const;
    const Eigen::MatrixXi& getIndices()  const;

    // 数据状态
    int vectorNum() const;
    int faceNum() const;

    // 加载/导入接口
    bool loadFromPath(const QString& path);
    bool loadFromOBJ(const QString& path);
    bool loadFromPLY(const QString& path);
    bool loadFromArray(const QVector<float> v);

private:
    Eigen::MatrixXf V, C, VN, FN, UV;
    Eigen::MatrixXi F;
    void normalizeVertices();
    void test();
};


#endif // MESH_H
