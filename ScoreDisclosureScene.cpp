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
	this->pushLeft = false;
	this->pushedLeft = false;
	
	this->isDrawScores = false;
	this->drawScoresCount = 0;

	LoadText load;
	std::string scores = load.Load("Text/Score.txt");

	for (auto teamBox : this->teamBoxes) {
		TextUtility textUtility;
		textUtility.Strtok(scores, ',');
		teamBox->SetScore(atoi(textUtility.Strtok(scores, ',').c_str()));
		teamBox->Initialize();
	}

}

void ScoreDisclosureScene::Update() {
	pushLeft = (GetMouseInput() & MOUSE_INPUT_LEFT);
	if (pushLeft && !pushedLeft) {
		isDrawScores = true;
	}

	pushedLeft = pushLeft;

	if (!isDrawScores) return;
	drawScoresCount++;

	const int stopCountPerTeam = 20;
	if (drawScoresCount / stopCountPerTeam <= this->teamBoxes.size() && drawScoresCount % stopCountPerTeam == 0) {
		const int index = drawScoresCount / 20 - 1;
		auto roulette = this->teamBoxes[index < this->teamBoxes.size() ? index : this->teamBoxes.size() - 1];
		roulette->StartDraw();
	}
}

void ScoreDisclosureScene::Render() {
	for (auto teamBox : this->teamBoxes) {
		teamBox->Render();
	}

	int window_size_x, window_size_y;
	GetWindowSize(&window_size_x, &window_size_y);

	int colorCode = 0x000080;
	int r = (colorCode >> 16) & 0xFF;
	int g = (colorCode >> 8) & 0xFF;
	int b = colorCode & 0xFF;
	SetFontSize(35);
	DrawFormatString(window_size_x / 2 - 100, 100, GetColor(r, g, b), "クイズ...: 24人");
}

void ScoreDisclosureScene::Release() {

}

void ScoreDisclosureScene::CreateTeamBoxes() {
	const int teamNum = 6;
	for (int i = 0; i < teamNum; i++) {
		int window_size_x, window_size_y;
		GetWindowSize(&window_size_x, &window_size_y);

		const float offsetSpace = 1000;
		const float rouletteWidth = window_size_x - offsetSpace;
		float space = rouletteWidth / (teamNum / 2);
		float a = ((i < teamNum / 2 ? i : i - (teamNum / 2)) + 1);
		Vector2 position{ offsetSpace / 2 + space * a - (space / 2) ,window_size_y / 2 - (float)(i < teamNum / 2 ? 250 : -100) };

		std::shared_ptr<TeamBox> teamBox = std::make_unique<TeamBox>(position);
		teamBox->Initialize();

		this->teamBoxes.push_back(teamBox);
	}


}