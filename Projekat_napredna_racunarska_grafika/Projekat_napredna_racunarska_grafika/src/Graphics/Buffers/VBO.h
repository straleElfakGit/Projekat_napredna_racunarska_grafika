#ifndef VBO_H
#define VBO_H

#include <vector>
#include "GLResource.h"
#include "Logging/Logger.h"

template<typename T>
class VBO : public GLResource
{
protected:
	virtual void DeleteSpecific() override;

public:
	VBO(T* vertexData, int arrayElementsNumber, GLenum usage = GL_STATIC_DRAW);
	VBO(GLsizeiptr sizeInBytes, T* vertexData, GLenum usage = GL_STATIC_DRAW);
	VBO(const std::vector<T>& vertexData, GLenum usage = GL_STATIC_DRAW);
	virtual ~VBO();

	virtual void Bind() const override;
	virtual void Unbind() const override;
};

template<typename T>
VBO<T>::VBO(T* vertexData, int arrayElementsNumber, GLenum usage)
{
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, arrayElementsNumber * sizeof(T), vertexData, usage);
	LOG_FUNC();
}

template<typename T>
VBO<T>::VBO(GLsizeiptr sizeInBytes, T* vertexData, GLenum usage)
{
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, sizeInBytes, vertexData, usage);
	LOG_FUNC();
}

template<typename T>
VBO<T>::VBO(const std::vector<T>& vertexData, GLenum usage)
{
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(T), vertexData.data(), usage);
	LOG_FUNC();
}

template<typename T>
VBO<T>::~VBO()
{
	Delete();
	LOG_FUNC();
}

template<typename T>
void VBO<T>::DeleteSpecific()
{
	glDeleteBuffers(1, &ID);
}

template<typename T>
void VBO<T>::Bind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, ID);
}

template<typename T>
void VBO<T>::Unbind() const
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

#endif // !VBO_H
