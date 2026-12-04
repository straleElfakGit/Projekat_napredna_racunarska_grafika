#ifndef SHADER_H
#define SHADER_H

#include <string>
#include "GLResource.h"

class Shader : public GLResource
{
protected:
	virtual void DeleteSpecific() override;

	GLuint CreateShader(GLenum type, const char* shaderSource, const std::string& Stype);
	void printCompileError(GLuint shaderID, const std::string& type);
public:
	Shader(std::string vertexFile, std::string fragmentFile);
	~Shader();

	virtual void Bind() const override;
	virtual void Unbind() const override;
	void Activate() const;
};

#endif // !SHADER_H
