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

bool Shader::CheckLinkStatus(GLuint programID) const
{
	GLint success = GL_FALSE;
	glGetProgramiv(programID, GL_LINK_STATUS, &success);
	if (success == GL_TRUE)
		return true;

	GLint logLength = 0;
	glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &logLength);

	std::vector<char> infoLog(logLength + 1, '\0');
	glGetProgramInfoLog(programID, logLength, nullptr, infoLog.data());

	LOG_ERR("SHADER_PROGRAM_LINKING_FAILED\n{}\n", infoLog.data());
	return false;
}

Shader::Shader(const std::string& vertexFile, const std::string& fragmentFile)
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

	const bool linked = CheckLinkStatus(ID);
	if (!linked) {
		glDeleteProgram(ID);
		ID = 0;
	}

	glDetachShader(ID, vertexShader);
	glDetachShader(ID, fragmentShader);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

std::unique_ptr<Shader> Shader::CreateUnique(const std::string& vertexFile, const std::string& fragmentFile)
{
	return std::make_unique<Shader>(vertexFile, fragmentFile);
}

Shader::Shader(const std::vector<ShaderInput>& shaderInputs)
{
	LOG_FUNC();
	int n = shaderInputs.size();
	std::vector<GLuint> shaderIDs(n);

	for (int i = 0; i < n; i++) {
		std::string shaderCode = FileReader::getFileContents(shaderInputs[i].shaderSource);
		shaderIDs[i] = CreateShader(shaderInputs[i].type, shaderCode.c_str(), shaderInputs[i].GetShaderType());
	}

	ID = glCreateProgram();
	for (int i = 0; i < n; i++)
		glAttachShader(ID, shaderIDs[i]);
	glLinkProgram(ID);

	const bool linked = CheckLinkStatus(ID);
	if (!linked) {
		glDeleteProgram(ID);
		ID = 0;
	}

	for (int i = 0; i < n; i++) {
		glDetachShader(ID, shaderIDs[i]);
		glDeleteShader(shaderIDs[i]);
	}
}

std::unique_ptr<Shader> Shader::CreateUnique(const std::vector<ShaderInput>& shaderInputs)
{
	return std::make_unique<Shader>(shaderInputs);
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

GLint Shader::GetUniformLocation(const std::string& name) const
{
	auto it = uniformLocationCache.find(name);
	if (it != uniformLocationCache.end())
		return it->second;

	int location = glGetUniformLocation(this->ID, name.c_str());
	if (location == -1)
		LOG_WARN("Uniform {} ne postoji.", name);
	uniformLocationCache[name] = location;
	return location;
}

void Shader::setBool(const std::string& name, bool value) const
{
	glUniform1i(GetUniformLocation(name), (int)value);
}

void Shader::setInt(const std::string& name, int value) const
{
	glUniform1i(GetUniformLocation(name), value);
}

void Shader::setTextureUnit(const std::string& name, int value) const
{
	glUniform1i(GetUniformLocation(name), value);
}

void Shader::setUint(const std::string& name, unsigned int value) const
{
	glUniform1ui(GetUniformLocation(name), value);
}

void Shader::setFloat(const std::string& name, float value) const
{
	glUniform1f(GetUniformLocation(name), value);
}

void Shader::setMatrix(const std::string& name, const glm::mat4& matrix) const
{
	GLint matLocation = GetUniformLocation(name);
	glUniformMatrix4fv(matLocation, 1, GL_FALSE, glm::value_ptr(matrix));
}