#ifndef FILE_READER_H
#define FILE_READER_H

#include <string>

class FileReader
{
public:
	static std::string getFileContents(std::string filename);
};

#endif // !FILE_READER_H
