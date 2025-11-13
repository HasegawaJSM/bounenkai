#include "RouletteScene.h"
#include "DxLib.h"
#include "LoadText.h"
#include "Member.h"
#include "TextUtility.h"

RouletteScene::RouletteScene() :IScene() {
	this->CreateRoulettes();
}

RouletteScene::~RouletteScene() {

}

void RouletteScene::Initialize() {
	this->pushLeft = false;
	this->pushedLeft = false;
	this->isStop = false;
	this->stopCount = 0;

	for (auto roulette : this->roulettes) {
		roulette->Initialize();
	}
}

void RouletteScene::Update() {
	for (auto roulette : this->roulettes) {
		roulette->Update();
	}

	if (isStop) {
		stopCount++;
	
		const int stopCountPerRoulette = 20;
		if (stopCount / stopCountPerRoulette <= roulettes.size() && stopCount % stopCountPerRoulette == 0) {
			auto roulette = this->roulettes[stopCount / 20 - 1];
			roulette->Stop();
		}
	}

	pushLeft = (GetMouseInput() & MOUSE_INPUT_LEFT);
	if (pushLeft && !pushedLeft) {
		isStop = true;
	}

	pushedLeft = pushLeft;
}

void RouletteScene::Render() {
	for (auto roulette : this->roulettes) {
		roulette->Render();
	}
}

void RouletteScene::Release() {

}

void RouletteScene::CreateRoulettes() {
	TextUtility textUtility;
	LoadText loadText;
	std::string memberText = loadText.Load("Text/Member.txt");

	const int rouletteNum = 6;
	for (int i = 0; i < rouletteNum; i++) {
		int window_size_x, window_size_y;
		GetWindowSize(&window_size_x, &window_size_y);

		const float offsetSpace = 1000;
		const float rouletteWidth = window_size_x - offsetSpace;
		float space =  rouletteWidth / (rouletteNum / 2);
		float a = ((i < rouletteNum / 2 ? i : i - (rouletteNum / 2)) + 1);
		Vector2 position{ offsetSpace /2 + space * a - (space / 2) ,window_size_y / 2 - (float)(i < rouletteNum / 2 ? 300 : - 50)};
		std::shared_ptr<Roulette> roulette = std::make_unique<Roulette>(Vector2(position));

		// チーム名
		std::string teamNeme = textUtility.Strtok(memberText, ',');
		// メンバー取得
		std::vector<std::shared_ptr<Member>> members;
		int memberNum = atoi(textUtility.Strtok(memberText, ',').c_str());

		for (int memberIndex = 0; memberIndex < memberNum; memberIndex++) {
			std::shared_ptr<Member> member = std::make_shared<Member>();

			member->name = textUtility.Strtok(memberText, ',');
			member->iconTexturePath = textUtility.Strtok(memberText, ',');

			members.push_back(member);
		}

		roulette->SetMembers(members);
		this->roulettes.push_back(roulette);
	}
}