#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include "GLResource.h"

class Shader : public GLResource
{
private:
	mutable std::unordered_map<std::string, int> uniformLocationCache;

protected:
	virtual void DeleteSpecific() override;

	GLuint CreateShader(GLenum type, const char* shaderSource, const std::string& Stype);
	void printCompileError(GLuint shaderID, const std::string& type);

	bool CheckLinkStatus(GLuint programID) const;

public:
	Shader(std::string vertexFile, std::string fragmentFile);
	static std::unique_ptr<Shader> CreateUnique(
		std::string vertexFile, std::string fragmentFile);

	~Shader();

	virtual void Bind() const override;
	virtual void Unbind() const override;
	void Activate() const;

	GLint GetUniformLocation(const std::string& name) const;

	void setBool(const std::string& name, bool value) const;
	void setInt(const std::string& name, int value) const;
	void setTextureUnit(const std::string& name, int value) const;
	void setUint(const std::string& name, unsigned int value) const;
	void setFloat(const std::string& name, float value) const;
	void setMatrix(const std::string& name, const glm::mat4& matrix) const;
};

#endif // !SHADER_H
