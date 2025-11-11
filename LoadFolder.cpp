#include "LoadFolder.h"
#include <filesystem>

std::vector<std::string> LoadFolder::GetFileNames(std::string folder_path, std::vector<std::string> extensions) {
	std::vector<std::string> file_names;

	std::filesystem::path path(folder_path);
	if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) return file_names;

	for (const auto& ite : std::filesystem::directory_iterator(path)) {
		if (!ite.is_regular_file()) continue;

		std::string file = ite.path().filename().string();
		std::string extension = ite.path().extension().string();
		for (const auto& ext : extensions) {
			if (extension == ext) {
				std::string file_name = folder_path + '/' + file;
				//リソースフォルダ名を削除して、フォルダ名とファイル名にする
				file_names.emplace_back(file_name.substr(file_name.find_first_of('/') + 1));
				break;
			}
		}
	}

	return file_names;
}

//png,jpg のみ対応
std::vector<std::string> LoadFolder::GetTextureNames(std::string folder_path) {
	return GetFileNames(folder_path, { ".png", ".jpg", });
}

//mp3,wav のみ対応
std::vector<std::string> LoadFolder::GetSoundNames(std::string folder_path) {
	return GetFileNames(folder_path, { ".mp3",".wav", });
}