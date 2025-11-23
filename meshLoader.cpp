#include "meshLoader.h"

MeshLoader::MeshLoader(QOpenGLFunctions_3_3_Core *functions)
    :functions(functions)
{}

void MeshLoader::upload(Object &obj, bool unindex)
{
    Mesh &mesh = obj.mesh();
    MeshBuffer &meshBuffer = obj.buffer();

    clean(meshBuffer);

    GLuint VAO;
    functions->glGenVertexArrays(1, &VAO); //需要防止重入
    functions->glBindVertexArray(VAO);
    meshBuffer.setVAO(VAO);

    const Eigen::MatrixXi &F = mesh.getIndices();
    const Eigen::MatrixXf &V = mesh.getVertices();
    const Eigen::MatrixXf &C = mesh.getColors();
    const Eigen::MatrixXf &VN = mesh.getVectorNormals();
    const Eigen::MatrixXf &FN = mesh.getFaceNormals();
    const Eigen::MatrixXf &UV = mesh.getTexcoord();

    if (unindex) {
        uploadAttribute(meshBuffer, ATTR_POSITION,  unindexVertices(V, F), 3);
        uploadAttribute(meshBuffer, ATTR_NORMAL,   unindexVertices(VN, F), 3);
        uploadAttribute(meshBuffer, ATTR_FACE_NORMAL, unindexFaces(FN, F), 3);
        uploadAttribute(meshBuffer, ATTR_COLOR,     unindexVertices(C, F), 3);
        uploadAttribute(meshBuffer, ATTR_TEXCOORD, unindexVertices(UV, F), 2);
    } else {
        uploadAttribute(meshBuffer, ATTR_POSITION,     flattenMatrix(V), 3);
        uploadAttribute(meshBuffer, ATTR_NORMAL,      flattenMatrix(VN), 3);
        uploadAttribute(meshBuffer, ATTR_FACE_NORMAL, flattenMatrix(FN), 3);
        uploadAttribute(meshBuffer, ATTR_COLOR,        flattenMatrix(C), 3);
        uploadAttribute(meshBuffer, ATTR_TEXCOORD,    flattenMatrix(UV), 2);
        uploadIndices(meshBuffer, flattenMatrix(F));
    }

    functions->glBindVertexArray(0);

}

void MeshLoader::clean(MeshBuffer &meshBuffer)
{
    GLuint VAO = meshBuffer.getVAO();
    if (VAO != 0) {
        functions->glDeleteVertexArrays(1, &VAO);
        meshBuffer.setVAO(0);
    }
    for (int i = 0; i < 5; i++) {
        GLuint VBO = meshBuffer.getVBO(i);
        if (VBO != 0) {
            functions->glDeleteBuffers(1, &VBO);
            meshBuffer.setVBO(i, 0);
        }
    }
    GLuint EBO = meshBuffer.getEBO();
    if (EBO != 0) {
        functions->glDeleteBuffers(1, &EBO);
        meshBuffer.setEBO(0);
    }
}

void MeshLoader::uploadAttribute(MeshBuffer &meshBuffer, int location, const QVector<float> &data, int component)
{
    if(data.empty()) {
        functions->glDisableVertexAttribArray(location);
        return;
    }

    GLuint VBO;
    // 生成buffer，与当前ARRAY_BUFFER绑定，上传数据
    functions->glGenBuffers(1, &VBO);
    functions->glBindBuffer(GL_ARRAY_BUFFER, VBO); // 将buffer绑定为当前操作的buffer
    functions->glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.constData(), GL_STATIC_DRAW);
    // 设置VAO属性（与VAO绑定），开启属性
    functions->glVertexAttribPointer(location, component, GL_FLOAT, GL_FALSE, component * sizeof(float), (void*)0);
    functions->glEnableVertexAttribArray(location);
    // 解绑当前VBO解绑
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
    // 记录到device
    meshBuffer.setVBO(location, VBO);
}

void MeshLoader::uploadIndices(MeshBuffer &meshBuffer, const QVector<unsigned int> &data)
{
    GLuint EBO;
    // 生成buffer，与当前ELEMENT_ARRAY_BUFFER绑定（同时绑定到VAO），上传数据
    functions->glGenBuffers(1, &EBO);
    functions->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    functions->glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.size() * sizeof(unsigned int), data.constData(), GL_STATIC_DRAW);
    meshBuffer.setEBO(EBO);
}

QVector<float> MeshLoader::flattenMatrix(const Eigen::MatrixXf &matrix)
{
    QVector<float> flattened(matrix.size());
    int r = matrix.rows();
    int c = matrix.cols();
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            flattened[i * c + j] = matrix(i, j);
        }
    }
    return flattened;
}

QVector<unsigned int> MeshLoader::flattenMatrix(const Eigen::MatrixXi &matrix)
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

QVector<float> MeshLoader::unindexVertices(const Eigen::MatrixXf &vectors, const Eigen::MatrixXi &indices) const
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

QVector<float> MeshLoader::unindexFaces(const Eigen::MatrixXf &faces, const Eigen::MatrixXi &indices) const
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
