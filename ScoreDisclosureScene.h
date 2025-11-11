#pragma once
#include <memory>
#include <vector>
#include "IScene.h"
#include "TeamBox.h"

class ScoreDisclosureScene : public IScene
{
private:
	std::vector<std::shared_ptr<TeamBox>> teamBoxes;
public:
	ScoreDisclosureScene();
	~ScoreDisclosureScene() override;

	void Initialize() override;
	void Update() override;
	void Render() override;
	void Release() override;

	void CreateTeamBoxes();
};