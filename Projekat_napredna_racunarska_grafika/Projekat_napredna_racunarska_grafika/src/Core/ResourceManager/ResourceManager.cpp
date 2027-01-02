#include "ResourceManager.h"
#include "Logging/Logger.h"

Shader* ResourceManager::GetOrLoadShader(const std::string& name, const std::string& vertPath, const std::string& fragPath)
{
	auto it = shaders.find(name);
	if (it != shaders.end())
		return it->second.get();

	LOG_INFO("Loading new Shader: {}", name);

	auto shader = Shader::CreateUnique(vertPath, fragPath);
	Shader* rawPtr = shader.get();
	shaders[name] = std::move(shader);
	return rawPtr;
}

Shader* ResourceManager::GetOrLoadShader(const std::string& name, const std::vector<ShaderInput>& shaderInputs)
{
	auto it = shaders.find(name);
	if (it != shaders.end())
		return it->second.get();

	LOG_INFO("Loading new Shader: {}", name);

	auto shader = Shader::CreateUnique(shaderInputs);
	Shader* rawPtr = shader.get();
	shaders[name] = std::move(shader);
	return rawPtr;
}

Shader* ResourceManager::GetShader(const std::string& name)
{
	auto it = shaders.find(name);
	if (it != shaders.end())
		return it->second.get();

	LOG_WARN("Desila se greska prilikom trazenja shader-a sa imenom: {}", name);
	return nullptr;
}

Texture* ResourceManager::GetOrLoadTexture(const std::string& name, const std::string& image, GLuint slot, const TextureSettings& settings)
{
	auto it = textures.find(name);
	if (it != textures.end())
		return it->second.get();

	LOG_INFO("Loading new Texture: {}", name);

	auto texture = Texture::CreateUnique(image, slot, settings);
	Texture* rawPtr = texture.get();
	textures[name] = std::move(texture);
	return rawPtr;
}

Texture* ResourceManager::GetTexture(const std::string& name)
{
	auto it = textures.find(name);
	if (it != textures.end())
		return it->second.get();

	LOG_WARN("Desila se greska prilikom trazenja teksture sa imenom: {}", name);
	return nullptr;
}

void ResourceManager::ClearAll()
{
	shaders.clear();
	textures.clear();
}