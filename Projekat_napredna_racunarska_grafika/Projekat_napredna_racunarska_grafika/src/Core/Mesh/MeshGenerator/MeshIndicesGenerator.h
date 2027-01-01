#ifndef MESH_INDICES_GENERATOR_H
#define MESH_INDICES_GENERATOR_H

#include <glad/glad.h>
#include <vector>

class MeshIndicesGenerator
{
private:
	static std::vector<GLuint> GenerateQuadraticMeshTriangles(int numRows, int numCols);
	static std::vector<GLuint> GenerateQuadraticMeshTriangleStrip(int numRows, int numCols);
	static int IndexOfRowAndCol(int row, int col, int width);
public:
	static std::vector<GLuint> GenerateQuadraticMesh(int numRows, int numCols, GLenum mode = GL_TRIANGLE_STRIP);
};

#endif // !MESH_INDICES_GENERATOR_H
