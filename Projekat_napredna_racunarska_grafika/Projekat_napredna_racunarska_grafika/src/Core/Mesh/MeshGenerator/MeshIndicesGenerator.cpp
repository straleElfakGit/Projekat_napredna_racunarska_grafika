#include "MeshIndicesGenerator.h"
#include "Logging/Logger.h"

#define RESTART_INDEX 0xffffffff
#define INDICES_PER_TRIANGLE 3

int MeshIndicesGenerator::IndexOfRowAndCol(int row, int col, int width)
{
	return row * width + col;
}

std::vector<GLuint> MeshIndicesGenerator::GenerateQuadraticMesh(int numRows, int numCols, GLenum mode)
{
	if (mode == GL_TRIANGLES)
		return MeshIndicesGenerator::GenerateQuadraticMeshTriangles(numRows, numCols);
	if (mode == GL_TRIANGLE_STRIP)
		return MeshIndicesGenerator::GenerateQuadraticMeshTriangleStrip(numRows, numCols);
	LOG_ERR("Tip mora da bude jedan od ponudjena dve: GL_TRIANGLES ili GL_TRIANGLE_STRIP");
	return std::vector<GLuint>();
}

std::vector<GLuint> MeshIndicesGenerator::GenerateQuadraticMeshTriangles(int numRows, int numCols)
{
	int indicesPerQuad = INDICES_PER_TRIANGLE << 1;
	int indicesNum = numRows * numCols * indicesPerQuad;
	int br = 0;
	int width = numCols + 1;
	std::vector<GLuint> indices(indicesNum);
	for (int row = 0; row < numRows; row++) {
		for (int col = 0; col < numCols; col++) {
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row, col, width);
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row + 1, col, width);
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row, col + 1, width);

			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row, col + 1, width);
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row + 1, col, width);
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row + 1, col + 1, width);
		}
	}
	return indices;
}

std::vector<GLuint> MeshIndicesGenerator::GenerateQuadraticMeshTriangleStrip(int numRows, int numCols)
{
	int indicesPerRow = ((numCols + 1) << 1) + 1;
	int indicesNum = indicesPerRow * numRows;
	int br = 0;
	int width = numCols + 1;
	std::vector<GLuint> indices(indicesNum);
	for (int row = 0; row < numRows; row++) {
		for (int col = 0; col <= numCols; col++) {
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row, col, width);
			indices[br++] = MeshIndicesGenerator::IndexOfRowAndCol(row + 1, col, width);
		}
		indices[br++] = RESTART_INDEX;
	}
	return indices;
}