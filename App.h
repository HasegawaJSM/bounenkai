#pragma once
#include "SceneManager.h"

class App
{
private:
	SceneManager sceneManager;

public:
	void Initialize();
	void Update();
	void Render();
	void Release();
};