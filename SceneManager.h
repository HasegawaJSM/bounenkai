#pragma once
#include <string>
#include <memory>
#include <vector>
#include "IScene.h"

class SceneManager
{
private:
	struct Scene {
		std::string name;
		std::shared_ptr<IScene> scene;
	};

	std::vector<Scene> scenes;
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

