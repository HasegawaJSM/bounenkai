#pragma once
#include <memory>
#include <vector>
#include "IScene.h"
#include "Roulette.h"

class RouletteScene : public IScene
{
private:
	std::vector<std::shared_ptr<Roulette>> roulettes;

	bool pushLeft;
	bool pushedLeft;
	bool isStop;
	int stopCount;

public:
	RouletteScene();
	~RouletteScene() override;

	void Initialize() override;
	void Update() override;
	void Render() override;
	void Release() override;

	void CreateRoulettes();
};