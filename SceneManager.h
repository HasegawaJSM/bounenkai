#pragma once
#include <string>
#include <memory>
#include <map>
#include "IScene.h"

class SceneManager
{
private:
	std::map<std::string, std::shared_ptr<IScene>> scenes;
	std::weak_ptr<IScene> currentScene;

	bool pushRigh;
	bool pushedRigh;

public:
	void CreateScenes();
	void ChangeScene(std::string nextcene);
	
	void Initialize();
	void Update();
	void Render();
	void Release();
};

