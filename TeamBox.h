#pragma once
#include <memory>
#include <string>
#include "BaseCore.h"
#include "ScoreMemberIcon.h"
class TeamBox
{
	Vector2 position;
	std::unique_ptr<ScoreMemberIcon> memberIcon;
	std::string memberName;
	int score;
	bool isStartDraw;

public:
	TeamBox(Vector2 position);

	void Initialize();
	void Update();
	void Render();
	void Release();

	void SetScore(int score);
	void StartDraw();
};
