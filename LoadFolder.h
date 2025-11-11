#pragma once
#include <string>
#include <vector>

class LoadFolder
{
private:
	std::vector<std::string> GetFileNames(std::string folder_path, std::vector<std::string> extensions);
public:
	std::vector<std::string> GetTextureNames(std::string folder_path);
	std::vector<std::string> GetSoundNames(std::string folder_path);
};