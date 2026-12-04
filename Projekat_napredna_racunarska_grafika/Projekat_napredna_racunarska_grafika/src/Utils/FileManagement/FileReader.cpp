#include <fstream>
#include "FileReader.h"
#include "Logging/Logger.h"

std::string FileReader::getFileContents(std::string filename)
{
	std::ifstream file(filename, std::ios::binary);
	if (file.good())
	{
		std::string contents;
		file.seekg(0, std::ios::end);
		contents.resize(file.tellg());
		file.seekg(0, std::ios::beg);
		file.read(&contents[0], contents.size());
		file.close();
		return(contents);
	}
	LOG_ERR("Fajl {} nije otvoren.", filename);
	return {};
}