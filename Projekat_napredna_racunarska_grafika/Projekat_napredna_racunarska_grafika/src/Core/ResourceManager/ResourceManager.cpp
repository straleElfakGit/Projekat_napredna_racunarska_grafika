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

Shader* ResourceManager::GetShader(const std::string& name)
{
	auto it = shaders.find(name);
	if (it != shaders.end())
		return it->second.get();

	LOG_WARN("Desila se greska prilikom trazenja shader-a sa imenom: {}", name);
	return nullptr;
}

void ResourceManager::ClearAll()
{
	shaders.clear();
}