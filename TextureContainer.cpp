#include "TextureContainer.h"
#include "DxLib.h"
#include "LoadFolder.h"
#include "TextUtility.h"

TextureContainer::TextureContainer() {

}

TextureContainer::~TextureContainer() {
	Release();
}

void TextureContainer::LoadSceneTextures(const std::string& folder_path) {
	ReleaseScene();

	LoadFolder load_folder;
	const std::string current_directory = "./";
	const std::vector<std::string> texture_names = load_folder.GetTextureNames(current_directory + "Texture/" + folder_path);
	for (const auto& texture_name : texture_names) {
		int texture = LoadGraph(texture_name.c_str());
		std::string name = TextUtility::FileNameExtraction(texture_name);
		scene_textures_.emplace(name, std::make_shared<int>(texture));
	}
}

void TextureContainer::LoadUtilityTextures() {
	LoadFolder load_folder;
	const std::string current_directory = "./";
	const std::vector<std::string> texture_names = load_folder.GetTextureNames(current_directory + "Texture/Utility");
	for (const auto& texture_name : texture_names) {
		int texture = LoadGraph(texture_name.c_str());
		std::string name = TextUtility::FileNameExtraction(texture_name);
		utility_textures_.emplace(name, std::make_shared<int>(texture));
	}
}

std::shared_ptr<int> TextureContainer::GetTexture(const std::string& texture_name) {
	if (scene_textures_.find(texture_name) != scene_textures_.end()) {
		return scene_textures_[texture_name];
	}
	if (utility_textures_.find(texture_name) != utility_textures_.end()) {
		return utility_textures_[texture_name];
	}
	return utility_textures_["NoImage"];
}

void TextureContainer::ReleaseScene() {
	for (auto texture : scene_textures_) {
		DeleteGraph(*texture.second.get());
	}
	scene_textures_.clear();
}

void TextureContainer::Release() {
	ReleaseScene();

	for (auto texture : utility_textures_) {
		DeleteGraph(*texture.second.get());
	}
	utility_textures_.clear();
}