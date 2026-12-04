#ifndef GLRESOURCE_H
#define GLRESOURCE_H

#include <glad/glad.h>
#include "Deleteable.h"

class GLResource : public Deleteable
{
protected:
	GLuint ID;

public:
	GLResource();
	virtual ~GLResource();

	virtual void Bind() const = 0;
	virtual void Unbind() const = 0;
};

#endif // !GLRESOURCE_H
