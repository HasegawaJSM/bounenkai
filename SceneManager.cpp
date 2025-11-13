#include "SceneManager.h"
#include <algorithm>
#include "DxLib.h"
#include "RouletteScene.h"
#include "ScoreDisclosureScene.h"
#include "QuizScene.h"

/*
* シーン作成
*/
void SceneManager::CreateScenes(){
	this->scenes.emplace_back("Roulette", std::make_shared<RouletteScene>());
	this->scenes.emplace_back("Quiz", std::make_shared<QuizScene>());
	this->scenes.emplace_back("ScoreDisclosure", std::make_shared<ScoreDisclosureScene>());
}

/*
* シーン切り替え
* 
* @param nextScene 次のシーン名
*/ 
void SceneManager::ChangeScene(std::string nextScene) {
	auto iter = std::find_if(
		scenes.begin(),
		scenes.end(),
		[nextScene](const Scene& s) { return s.name == nextScene; }
	);

	if (iter == scenes.end()) return;

	this->Release();

	currentScene = iter->scene;
	this->Initialize();
}

void SceneManager::Initialize(){
	currentScene.lock()->Initialize();
}

void SceneManager::Update(){
	if (currentScene.expired()) return;
	currentScene.lock()->Update();

	// シーン切り替え
	pushRigh = (GetMouseInput() & MOUSE_INPUT_RIGHT);
	if (pushRigh && !pushedRigh) {

		// 次のシーンに切り替え
		for (auto it = scenes.begin(); it != scenes.end(); it++) {
			if (it->scene == currentScene.lock()) {
				auto next = std::next(it);
				this->ChangeScene(next == scenes.end() ? scenes.begin()->name : next->name);
				break;
			}
		}
	}

	pushedRigh = pushRigh;

}

void SceneManager::Render(){
	if (currentScene.expired()) return;
	currentScene.lock()->Render();
}

void SceneManager::Release(){
	if (currentScene.expired()) return;
	currentScene.lock()->Release();
}