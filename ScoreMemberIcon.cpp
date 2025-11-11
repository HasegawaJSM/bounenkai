#include "ScoreMemberIcon.h"
#include "DxLib.h"
#include "ServiceLocator.h"
#include "TextureContainer.h"

ScoreMemberIcon::ScoreMemberIcon() {
	this->position = position;
}

void ScoreMemberIcon::SetPosition(Vector2 position) {
	this->position = position;
}

void ScoreMemberIcon::SetTexture(std::string texture) {
	iconTexture = ServiceLocator::Instance().Resolve<TextureContainer>()->GetTexture(texture);
}

void ScoreMemberIcon::Render() {
	if (iconTexture.expired()) return;

	const Vector2 drawPosition{ this->position.x - iconSize / 2,this->position.y - iconSize / 2 };

	DrawGraph(drawPosition.x, drawPosition.y, *iconTexture.lock().get(), true);
}