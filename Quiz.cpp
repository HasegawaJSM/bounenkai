#include "Quiz.h"
#include "DxLib.h"
#include "BaseCore.h"

Quiz::Quiz(std::string quiz) {
	this->quiz = quiz;
}

void Quiz::Initialize() {
	this->quizDrawCount = 0;
}

void Quiz::Update() {
	quizDrawCount++;
}

void Quiz::Render() {
	const Vector2 position {300,300};

	SetFontSize(40);

	const int drawCountSpeed = 5;
	const int drawTextSize = quizDrawCount / drawCountSpeed;
	std::string drawQuizText = quiz.substr(0,drawTextSize);


	int colorCode = 0x000080;
	int r = (colorCode >> 16) & 0xFF;
	int g = (colorCode >> 8) & 0xFF;
	int b = colorCode & 0xFF;
	DrawFormatString(position.x, position.y, GetColor(r, g, b), drawQuizText.c_str());
}