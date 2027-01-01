#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <memory>
#include <stb/stb_image.h>
#include <string>

#include "GLResource.h"

struct TextureSettings
{
	bool mipmaps = true;
	bool flipY = true;
	GLenum minFilter = GL_LINEAR_MIPMAP_LINEAR;
	GLenum magFilter = GL_LINEAR;
	GLenum wrap = GL_CLAMP_TO_EDGE;
};

class Texture : public GLResource
{
private:
	GLenum type;
	GLuint unit;

protected:
	virtual void DeleteSpecific() override;

public:
	static std::unique_ptr<Texture> CreateUnique(const std::string& image, GLuint slot, const TextureSettings& settings = {});

	Texture(const std::string& image, GLuint slot, const TextureSettings& settings = {});
	~Texture();

	void SetFilter(GLenum minFilter, GLenum magFilter);

	int GetTextureUnit() const { return static_cast<int>(unit); }

	virtual void Bind() const override;
	virtual void Unbind() const override;
};

#endif // !TEXTURE_H
