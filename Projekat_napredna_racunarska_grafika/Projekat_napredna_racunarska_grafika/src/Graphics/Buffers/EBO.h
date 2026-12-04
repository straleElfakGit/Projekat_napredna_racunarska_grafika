#ifndef EBO_H
#define EBO_H

#include <vector>
#include "GLResource.h"
#include "Logging/Logger.h"

template<typename T>
class EBO : public GLResource
{
protected:
	virtual void DeleteSpecific() override;

public:
	EBO(T* indices, int indicesNumber, GLenum usage = GL_STATIC_DRAW);
	EBO(GLsizeiptr sizeInBytes, T* indices, GLenum usage = GL_STATIC_DRAW);
	EBO(const std::vector<T>& indices, GLenum usage = GL_STATIC_DRAW);
	virtual ~EBO();

	virtual void Bind() const override;
	virtual void Unbind() const override;
};

template<typename T>
EBO<T>::EBO(T* indices, int indicesNumber, GLenum usage)  
{
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesNumber * sizeof(T), indices, usage);
	LOG_FUNC();
}

template<typename T>
EBO<T>::EBO(GLsizeiptr sizeInBytes, T* indices, GLenum usage)
{
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeInBytes, indices, usage);
	LOG_FUNC();
}

template<typename T>
EBO<T>::EBO(const std::vector<T>& indices, GLenum usage)
{
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(T), indices.data(), usage);
	LOG_FUNC();
}

template<typename T>
EBO<T>::~EBO()
{
	Delete();
	LOG_FUNC();
}

template<typename T>
void EBO<T>::DeleteSpecific()
{
	glDeleteBuffers(1, &ID);
}

template<typename T>
void EBO<T>::Bind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
}

template<typename T>
void EBO<T>::Unbind() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

#endif // !EBO_H
