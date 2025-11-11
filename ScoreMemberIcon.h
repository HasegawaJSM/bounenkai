#pragma once
#include <memory>
#include <string>
#include "BaseCore.h"

class ScoreMemberIcon
{
private:
	std::weak_ptr<int> iconTexture;
	Vector2 position;
	const int iconSize = 100;

public:
	ScoreMemberIcon();

	void SetPosition(Vector2 position);
	void SetTexture(std::string texture);
	void Render();

	int GetIconSize() { return iconSize; }
};