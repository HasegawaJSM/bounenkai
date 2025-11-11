#pragma once
#include <unordered_map>
#include <memory>
#include <string>

class TextureContainer
{
public:
	TextureContainer();
	~TextureContainer();
	void LoadSceneTextures(const std::string& folder_path);
	void LoadUtilityTextures();
	std::shared_ptr<int> GetTexture(const std::string& texture_name);
	void Release();
private:
	std::unordered_map<std::string, std::shared_ptr<int>> scene_textures_;
	std::unordered_map<std::string, std::shared_ptr<int>> utility_textures_;

	void ReleaseScene();
};