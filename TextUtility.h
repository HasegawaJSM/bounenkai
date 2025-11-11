#pragma once
#include <string>

class TextUtility
{
public:
	std::string Strtok(std::string& s, char t);
	static std::string DeleteNewLine(const std::string& str);
	static std::string FileNameExtraction(const std::string& str);
};