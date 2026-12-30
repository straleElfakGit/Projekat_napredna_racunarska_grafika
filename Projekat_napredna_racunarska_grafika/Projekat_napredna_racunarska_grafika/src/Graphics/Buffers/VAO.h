#ifndef VAO_H
#define VAO_H

#include "GLResource.h"
#include "Buffers/VBO.h"

template<typename T>
class VAO : public GLResource
{
protected:
	virtual void DeleteSpecific() override;

public:
	VAO();
	~VAO();

	void LinkAttrib(VBO<T>& vbo, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset);
	virtual void Bind() const override;
	virtual void Unbind() const override;
};

template<typename T>
VAO<T>::VAO()
{
	glGenVertexArrays(1, &ID);
	glBindVertexArray(ID);
	LOG_FUNC();
}

template<typename T>
void VAO<T>::LinkAttrib(VBO<T>& vbo, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset)
{
	vbo.Bind();
	glBindVertexArray(ID);
	glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
	glEnableVertexAttribArray(layout);
	glBindVertexArray(0);
}

template<typename T>
inline VAO<T>::~VAO()
{
	Delete();
	LOG_FUNC();
}

template<typename T>
void VAO<T>::DeleteSpecific()
{
	glDeleteVertexArrays(1, &ID);
}

template<typename T>
void VAO<T>::Bind() const
{
	glBindVertexArray(ID);
}

template<typename T>
void VAO<T>::Unbind() const
{
	glBindVertexArray(0);
}

#endif //!VAO_H