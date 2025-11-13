#pragma once
#include <string>
class Quiz
{
private:
	std::string quiz;
	int quizDrawCount;

public:
	Quiz(std::string quiz);

	void Initialize();
	void Update();
	void Render();
};