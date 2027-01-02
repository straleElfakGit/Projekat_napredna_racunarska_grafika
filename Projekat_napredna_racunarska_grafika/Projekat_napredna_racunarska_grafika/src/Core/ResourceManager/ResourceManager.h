#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <string>
#include <unordered_map>
#include <memory>

#include "Shader.h"
#include "Texture/Texture.h"

class ResourceManager
{
private:
	std::unordered_map<std::string, std::unique_ptr<Shader>> shaders;
	std::unordered_map<std::string, std::unique_ptr<Texture>> textures;

	ResourceManager() = default;
	~ResourceManager() { ClearAll(); }

public:
	static ResourceManager& GetInstance()
	{
		static ResourceManager instance;
		return instance;
	}

	ResourceManager(const ResourceManager&) = delete;
	ResourceManager& operator=(const ResourceManager&) = delete;

	Shader* GetOrLoadShader(const std::string& name, const std::string& vertPath, const std::string& fragPath);
	Shader* GetOrLoadShader(const std::string& name, const std::vector<ShaderInput>& shaderInputs);
	Shader* GetShader(const std::string& name);

	Texture* GetOrLoadTexture(const std::string& name, const std::string& image, GLuint slot, const TextureSettings& settings = {});
	Texture* GetTexture(const std::string& name);

	void ClearAll();
};

#endif // !RESOURCE_MANAGER_H
