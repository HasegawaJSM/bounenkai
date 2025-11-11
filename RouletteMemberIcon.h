#pragma once
#include <string>
#include <memory>
#include "BaseCore.h"

class RouletteMemberIcon {
private:
	Vector2 position;
	std::weak_ptr<int> iconTexture;
	std::string mamberName;

	const float iconSize = 100;
public:
	RouletteMemberIcon(std::string iconTexture, std::string mamberName);
	~RouletteMemberIcon();

	void Initialize();
	void Render();
	void Release();

	void SetPosition(Vector2 position) { this->position = position; }
	float GetIconSize() { return iconSize; }
};