#include "Shader.h"
#include "Logging/Logger.h"
#include "FileManagement/FileReader.h"

#define COMPILE_ERROR_BUFFER_SIZE 1024

void Shader::printCompileError(GLuint shaderID, const std::string& type)
{
	char infoLog[COMPILE_ERROR_BUFFER_SIZE];
	glGetShaderInfoLog(shaderID, COMPILE_ERROR_BUFFER_SIZE, nullptr, infoLog);
	LOG_ERR("{}_SHADER_COMPILATION_FAILED\n{}\n", type, infoLog);
}

GLuint Shader::CreateShader(GLenum type, const char* shaderSource, const std::string& Stype)
{
	GLuint shaderID = glCreateShader(type);
	glShaderSource(shaderID, 1, &shaderSource, nullptr);
	glCompileShader(shaderID);

	int success;
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
	if (!success)
		printCompileError(shaderID, Stype);

	return shaderID;
}

Shader::Shader(std::string vertexFile, std::string fragmentFile)
{
	LOG_FUNC();

	std::string vertexCode = FileReader::getFileContents(vertexFile);
	std::string fragmentCode = FileReader::getFileContents(fragmentFile);

	GLuint vertexShader = CreateShader(GL_VERTEX_SHADER, vertexCode.c_str(), "VERTEX");
	GLuint fragmentShader = CreateShader(GL_FRAGMENT_SHADER, fragmentCode.c_str(), "FRAGMENT");

	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	glLinkProgram(ID);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

Shader::~Shader()
{
	LOG_FUNC();
	Delete();
}

void Shader::Activate() const
{
	glUseProgram(ID);
}

void Shader::Bind() const
{
	glUseProgram(ID);
}

void Shader::Unbind() const
{
	glUseProgram(0);
}

void Shader::DeleteSpecific()
{
	glDeleteProgram(ID);
}