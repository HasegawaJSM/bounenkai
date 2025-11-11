#include "App.h"
#include "ServiceLocator.h"
#include "TextureContainer.h"

void App::Initialize() {
	ServiceLocator::Instance().RegisterInstance<TextureContainer>(std::make_shared<TextureContainer>());
	ServiceLocator::Instance().Resolve<TextureContainer>()->LoadUtilityTextures();

	sceneManager.CreateScenes();

	sceneManager.ChangeScene("Roulette");
}

void App::Update() {
	sceneManager.Update();
}

void App::Render() {
	sceneManager.Render();
}

void App::Release() {
	sceneManager.Release();

	ServiceLocator::Instance().Resolve<TextureContainer>()->Release();
}