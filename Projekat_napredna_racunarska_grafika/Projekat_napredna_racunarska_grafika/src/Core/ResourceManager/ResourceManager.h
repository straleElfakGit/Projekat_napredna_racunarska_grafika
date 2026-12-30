#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include <string>
#include <unordered_map>
#include <memory>

#include "Shader.h"

class ResourceManager
{
private:
	std::unordered_map<std::string, std::unique_ptr<Shader>> shaders;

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
	Shader* GetShader(const std::string& name);

	void ClearAll();
};

#endif // !RESOURCE_MANAGER_H
