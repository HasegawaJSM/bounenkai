#include "SceneManager.h"
#include "DxLib.h"
#include "RouletteScene.h"
#include "ScoreDisclosureScene.h"
#include "QuizScene.h"

/*
* シーン作成
*/
void SceneManager::CreateScenes(){
	scenes["Roulette"] = std::make_unique<RouletteScene>();
	scenes["Quiz"] = std::make_unique<QuizScene>();
	scenes["ScoreDisclosure"] = std::make_unique<ScoreDisclosureScene>();
}

/*
* シーン切り替え
* 
* @param nextScene 次のシーン名
*/ 
void SceneManager::ChangeScene(std::string nextScene) {
	const auto iter = scenes.find(nextScene);
	if (iter == scenes.end()) return;

	this->Release();

	currentScene = iter->second;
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
		for (auto it = scenes.begin(); it != scenes.end(); ++it) {
			if (it->second == currentScene.lock()) {
				auto next = std::next(it);
				this->ChangeScene(next == scenes.end() ?scenes.begin()->first : next->first);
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