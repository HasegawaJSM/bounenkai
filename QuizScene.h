#pragma once
#include <memory>
#include <vector>
#include "IScene.h"
#include "Quiz.h"

class QuizScene : public IScene
{
private:
	std::vector<std::shared_ptr<Quiz>> quizzes;
	std::weak_ptr<Quiz> currentQuiz;

	void CreateQuizzes();
public:
	QuizScene();
	~QuizScene() override;

	void Initialize() override;
	void Update() override;
	void Render() override;
	void Release() override;

	void NextQuiz();
};