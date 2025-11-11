#ifndef MODEL_H
#define MODEL_H

#include <QVector>
#include <QVector3D>
#include <igl/readOBJ.h>
#include <igl/readPLY.h>
#include <igl/per_face_normals.h>
#include <igl/per_vertex_normals.h>

class Model {
public:
    Model();

    const Eigen::MatrixXf& getVertices() const;
    const Eigen::MatrixXf& getColors()   const;
    const Eigen::MatrixXf& getVectorNormals() const;
    const Eigen::MatrixXf& getFaceNormals() const;
    const Eigen::MatrixXf& getTexcoord()  const;
    const Eigen::MatrixXi& getIndices()  const;

    QVector<float> getFlattenVertices() const;
    QVector<float> getFlattenColors() const;
    QVector<float> getFlattenVectorNormals() const;
    QVector<float> getFlattenFaceNormals() const;
    QVector<float> getFlattenTexcoord() const;
    QVector<unsigned int> getFlattenIndices() const;

    // 数据状态
    int vectorNum() const;
    int faceNum() const;

    // 加载/导入接口
    bool loadFromOBJ(const QString& path);
    bool loadFromPLY(const QString& path);
    bool loadFromArray(const QVector<float> v);

private:
    Eigen::MatrixXf V, C, VN, FN, UV;
    Eigen::MatrixXi F;

    QVector<float> flattenMatrix(const Eigen::MatrixXf &vectors) const;
    QVector<unsigned int> flattenMatrix(const Eigen::MatrixXi &vectors) const;
    void normalizeVertices();
    void test();
};


#endif // MODEL_H
