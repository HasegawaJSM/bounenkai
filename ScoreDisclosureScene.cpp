#include "ScoreDisclosureScene.h"
#include "DxLib.h"
#include "LoadText.h"
#include "TextUtility.h"

ScoreDisclosureScene::ScoreDisclosureScene() {
	this->CreateTeamBoxes();
}

ScoreDisclosureScene::~ScoreDisclosureScene() {

}

void ScoreDisclosureScene::Initialize() {
	LoadText load;
	std::string scores = load.Load("Text/Score.txt");

	for (auto teamBox : this->teamBoxes) {
		TextUtility textUtility;
		textUtility.Strtok(scores, ',');
		teamBox->SetScore(atoi(textUtility.Strtok(scores, ',').c_str()));
	}
}

void ScoreDisclosureScene::Update() {

}

void ScoreDisclosureScene::Render() {
	for (auto teamBox : this->teamBoxes) {
		teamBox->Render();
	}
}

void ScoreDisclosureScene::Release() {

}

void ScoreDisclosureScene::CreateTeamBoxes() {
	const int teamNum = 5;
	for (int i = 0; i < teamNum; i++) {
		int window_size_x, window_size_y;
		GetWindowSize(&window_size_x, &window_size_y);

		const float offsetSpace = 500;
		const float teamWidth = window_size_x - offsetSpace;
		std::shared_ptr<TeamBox> teamBox = std::make_unique<TeamBox>(Vector2(teamWidth / (teamNum + 1) * (i + 1), 300));
		teamBox->Initialize();

		this->teamBoxes.push_back(teamBox);
	}
}