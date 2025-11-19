#include "model.h"

Model::Model() {}

const Eigen::MatrixXf& Model::getVertices() const { return V; }
const Eigen::MatrixXf& Model::getColors() const { return C; }
const Eigen::MatrixXf& Model::getVectorNormals() const { return VN; }
const Eigen::MatrixXf& Model::getFaceNormals() const { return FN; }
const Eigen::MatrixXf& Model::getTexcoord() const { return UV; }
const Eigen::MatrixXi& Model::getIndices()  const { return F; }

QVector<float> Model::getFlattenVertices() const { return flattenMatrix(V); }
QVector<float> Model::getFlattenColors() const { return flattenMatrix(C); }
QVector<float> Model::getFlattenVectorNormals() const { return flattenMatrix(VN); }
QVector<float> Model::getFlattenFaceNormals() const { return flattenMatrix(FN); }
QVector<float> Model::getFlattenTexcoord() const { return flattenMatrix(UV); }
QVector<unsigned int>   Model::getFlattenIndices()  const { return flattenMatrix(F); }

QVector<float> Model::getUnindexedVertices() const { return unindexVertices(V, F); }
QVector<float> Model::getUnindexedColors() const { return unindexVertices(C, F); }
QVector<float> Model::getUnindexedVectorNormals() const { return unindexVertices(VN, F); }
QVector<float> Model::getUnindexedFaceNormals() const { return unindexFaces(FN, F); }
QVector<float> Model::getUnindexedTexcoord() const { return unindexVertices(UV, F); }

int Model::vectorNum() const
{
    return V.size();
}

int Model::faceNum() const
{
    return F.rows();
}

bool Model::loadFromOBJ(const QString &path)
{
    Eigen::MatrixXf rawV;
    Eigen::MatrixXi rawF;
    bool success = igl::readOBJ(path.toStdString(), rawV, rawF);
    if (success) {
        V = rawV.leftCols(3);
        F = rawF;
        // 矫正变为[z x y]
        V.col(1).swap(V.col(2));
        V.col(0).swap(V.col(1));
        normalizeVertices();
        igl::per_face_normals(V, F, FN);
        igl::per_vertex_normals(V, F, VN);
    }
    return success;
}

bool Model::loadFromPLY(const QString &path)
{
    Eigen::MatrixXf rawV;
    Eigen::MatrixXi rawF;
    bool success = igl::readPLY(path.toStdString(), rawV, rawF);
    if (success) {
        V = rawV.leftCols(3);
        F = rawF;
        // 矫正变为[z x y]
        V.col(1).swap(V.col(2));
        V.col(0).swap(V.col(1));
        normalizeVertices();
        igl::per_face_normals(V, F, FN);
        igl::per_vertex_normals(V, F, VN);
    }
    return success;
}

bool Model::loadFromArray(const QVector<float> v)
{
    int len = v.size();
    if (len == 0 || len % 3 != 0) {
        return false;
    }
    int vnum = len / 3;
    int fnum = vnum / 3;
    V.resize(vnum, 3);
    F.resize(fnum, 3);
    for (int i = 0; i < vnum; i++) {
        for (int j = 0; j < 3; j++) {
            V(i, j) = v[i * 3 + j];
        }
    }
    for (int i = 0; i < fnum; i++) {
        for (int j = 0; j < 3; j++) {
            F(i, j) = i * 3 + j;
        }
    }
    //normalizeVertices();
    igl::per_face_normals(V, F, FN);
    igl::per_vertex_normals(V, F, VN);
    return true;
}

QVector<float> Model::flattenMatrix(const Eigen::MatrixXf &matrix) const
{
    QVector<float> flattened(matrix.size());
    // Eigen::Map<Eigen::VectorXf> left(flattened.data(), matrix.size()); // 将一段内存解释成vector或者matrix
    // Eigen::Map<const Eigen::VectorXf> right(matrix.data(), matrix.size());
    // left = right;
    int r = matrix.rows();
    int c = matrix.cols();
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            flattened[i * c + j] = matrix(i, j);
        }
    }
    return flattened;
}

QVector<unsigned int> Model::flattenMatrix(const Eigen::MatrixXi &matrix) const
{
    QVector<unsigned int> flattened(matrix.size());
    int r = matrix.rows();
    int c = matrix.cols();
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            flattened[i * c + j] = matrix(i, j);
        }
    }
    return flattened;
}

QVector<float> Model::unindexVertices(const Eigen::MatrixXf &vectors, const Eigen::MatrixXi &indices) const
{
    int faceNum = indices.rows();
    int vertexNum = indices.cols();
    int attriNum = vectors.cols();
    int vaNum = vertexNum * attriNum;
    QVector<float> unindexed(faceNum * vertexNum * attriNum);
    for (int i = 0; i < faceNum; i++) {
        for (int j = 0; j < vertexNum; j++) {
            for (int k = 0; k < attriNum; k++) {
                unindexed[i * vaNum + j * vertexNum + k] = vectors(indices(i, j), k);
            }
        }
    }
    return unindexed;
}

QVector<float> Model::unindexFaces(const Eigen::MatrixXf &faces, const Eigen::MatrixXi &indices) const
{
    int faceNum = indices.rows();
    int vertexNum = indices.cols();
    int attriNum = faces.cols();
    int vaNum = vertexNum * attriNum;
    QVector<float> unindexed(faceNum * vertexNum * attriNum);
    for (int i = 0; i < faceNum; i++) {
        for (int j = 0; j < vertexNum; j++) {
            for (int k = 0; k < attriNum; k++) {
                unindexed[i * vaNum + j * vertexNum + k] = faces(i, k);
            }
        }
    }
    return unindexed;
}

void Model::normalizeVertices()
{
    // AABB = Axis-Aligned Bounding Box
    Eigen::Vector3f min(1e9,1e9,1e9), max(-1e9,-1e9,-1e9);
    for (int i = 0; i < 3; i++) {
        max[i] = V.col(i).maxCoeff();
        min[i] = V.col(i).minCoeff();
    }
    Eigen::Vector3f translate = -(min + max) / 2;
    translate.z() = -min.z(); // 移动到0
    float scale = 1.0f / (max - min).maxCoeff();
    V.rowwise() += translate.transpose();
    V *= scale;
}

void Model::test()
{
    // 顶点坐标
    V.resize(5, 3);
    V <<0.0f,  0.0f,  0.5f,
        0.5f,  0.0f, -0.5f,
        0.0f,  0.5f, -0.5f,
        -0.5f, 0.0f, -0.5f,
        0.0f, -0.5f, -0.5f;

    // 顶点颜色
    C.resize(5, 3);
    C <<1.0f, 1.0f, 1.0f,
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 0.0f;

    F.resize(6, 3);
    F <<0, 1, 2,
        0, 2, 3,
        0, 3, 4,
        0, 4, 1,
        1, 2, 4,
        2, 3, 4;
}


