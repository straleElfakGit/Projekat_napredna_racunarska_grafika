#version 460 core

out vec2 uv;

uniform mat4 uProjView;
uniform float uHeightScale;
uniform float uWidthScale;
uniform sampler2D uHeightMap;

const int terrainSize = 1024;

void main()
{
	int gridY = gl_VertexID / (terrainSize + 1);
	int gridX = gl_VertexID % (terrainSize + 1);
	ivec2 textureIndices = ivec2(gridX, gridY);
	uv = vec2(gridX, terrainSize - gridY) / float(terrainSize);

	float texelValue = texelFetch(uHeightMap, textureIndices, 0).r;
	float height = texelValue * 65535.0f * uHeightScale;

	ivec2 terrainIndices = ivec2(textureIndices.x - 512, textureIndices.y - 512);
	vec3 pos = vec3(terrainIndices.x * 160.0f, height, terrainIndices.y * 160.0f);

	gl_Position = uProjView * vec4(pos * uWidthScale, 1.0f);
}