#include "Quiz.h"
#include "DxLib.h"
#include "BaseCore.h"

Quiz::Quiz(std::string quiz) {
	this->quiz = quiz;
}

void Quiz::Initialize() {

}

void Quiz::Update() {

}

void Quiz::Render() {
	const Vector2 position {100,100};

	SetFontSize(40);

	int colorCode = 0x000080;
	int r = (colorCode >> 16) & 0xFF;
	int g = (colorCode >> 8) & 0xFF;
	int b = colorCode & 0xFF;
	DrawFormatString(position.x, position.y, GetColor(r, g, b), quiz.c_str());
}