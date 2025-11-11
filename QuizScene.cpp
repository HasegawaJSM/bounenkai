#include "QuizScene.h"

QuizScene::QuizScene() :IScene() {
	this->CreateQuizzes();
}

QuizScene::~QuizScene() {

}

void QuizScene::CreateQuizzes() {
	std::shared_ptr<Quiz> quiz = std::make_unique<Quiz>("ƒNƒCƒY...");

	this->quizzes.push_back(quiz);
}

void QuizScene::Initialize() {
	this->NextQuiz();
}

void QuizScene::Update() {
	if (currentQuiz.expired()) return;
	currentQuiz.lock()->Update();
}

void QuizScene::Render() {
	if (currentQuiz.expired()) return;
	currentQuiz.lock()->Render();
}

void QuizScene::Release() {

}

void QuizScene::NextQuiz() {
	if (quizzes.empty()) return;

	currentQuiz = quizzes.front();
	currentQuiz.lock()->Initialize();
}