#include <fstream>
#include "FileReader.h"
#include "Logging/Logger.h"

std::string FileReader::getFileContents(std::string filename)
{
	std::ifstream file(filename, std::ios::binary);
	if (file.good())
	{
		auto fileSize = file.tellg();
		file.seekg(0, std::ios::end);

		std::string contents(static_cast<size_t>(fileSize), '\0');
		if (file.read(&contents[0], contents.size()))
		{
			LOG_ERR("Citanje fajla '{}' nije uspelo.", filename);
			return {};
		}
		file.close();
		return(contents);
	}
	LOG_ERR("Fajl {} nije otvoren.", filename);
	return {};
}