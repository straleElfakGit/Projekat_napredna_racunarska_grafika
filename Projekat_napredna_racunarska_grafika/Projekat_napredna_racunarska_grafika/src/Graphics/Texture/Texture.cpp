#include "Texture.h"
#include "Logging/Logger.h"

std::unique_ptr<Texture> Texture::CreateUnique(const std::string& image, GLuint slot, const TextureSettings& settings)
{
	return std::make_unique<Texture>(image, slot, settings);
}

Texture::Texture(const std::string& image, GLuint slot, const TextureSettings& settings)
	: type(GL_TEXTURE_2D), unit(slot)
{
	LOG_FUNC();

	const char* image_s = image.c_str();
	stbi_set_flip_vertically_on_load(settings.flipY);

	bool is16 = stbi_is_16_bit(image_s);
	int w, h, ch;
	void* data = is16 ?	static_cast<void*>(stbi_load_16(image_s, &w, &h, &ch, 0))
					  : static_cast<void*>(stbi_load(image_s, &w, &h, &ch, 0));
	
	ASSERT_MSG(data, "Tekstura nije ucitana: {}", image);
	ASSERT_MSG(ch == 1 || ch == 3 || ch == 4, "Nepodrzan broj kanala: {}", ch);

	const GLenum format = ch == 1 ? GL_RED : ch == 3 ? GL_RGB : GL_RGBA;
	const GLenum internal = ch == 1 ? (is16 ? GL_R16 : GL_R8)
		: ch == 3 ? (is16 ? GL_RGB16 : GL_RGB8)
		: (is16 ? GL_RGBA16 : GL_RGBA8);
	const int levels = settings.mipmaps ? 1 + (int)std::log2(std::max(w, h)) : 1;

	glCreateTextures(type, 1, &ID);
	glTextureStorage2D(ID, levels, internal, w, h);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTextureSubImage2D(ID, 0, 0, 0, w, h, format,
		is16 ? GL_UNSIGNED_SHORT : GL_UNSIGNED_BYTE, data);

	if (settings.mipmaps)
		glGenerateTextureMipmap(ID);

	glTextureParameteri(ID, GL_TEXTURE_MIN_FILTER, settings.minFilter);
	glTextureParameteri(ID, GL_TEXTURE_MAG_FILTER, settings.magFilter);
	glTextureParameteri(ID, GL_TEXTURE_WRAP_S, settings.wrap);
	glTextureParameteri(ID, GL_TEXTURE_WRAP_T, settings.wrap);

	stbi_image_free(data);
}

Texture::~Texture()
{
	LOG_FUNC();
	Delete();
}

void Texture::SetFilter(GLenum minFilter, GLenum magFilter)
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(type, ID);
	glTexParameteri(type, GL_TEXTURE_MIN_FILTER, minFilter);
	glTexParameteri(type, GL_TEXTURE_MAG_FILTER, magFilter);
	glBindTexture(type, 0);
}

void Texture::Bind() const
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(type, ID);
}

void Texture::Unbind() const
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(type, 0);
}

void Texture::DeleteSpecific()
{
	glDeleteTextures(1, &ID);
}