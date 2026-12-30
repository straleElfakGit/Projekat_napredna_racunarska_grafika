#version 460 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

out vec3 color;

uniform mat4 uProjView;
uniform float uScaleFactor;

void main()
{
	gl_Position = uProjView * vec4(uScaleFactor * aPos, 1.0f);
	color = aColor;
}