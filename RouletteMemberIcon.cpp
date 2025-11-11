#include "RouletteMemberIcon.h"
#include "DxLib.h"
#include "ServiceLocator.h"
#include "TextureContainer.h"

RouletteMemberIcon::RouletteMemberIcon(std::string iconTexture, std::string mamberName) {
    const auto texture = ServiceLocator::Instance().Resolve<TextureContainer>()->GetTexture(iconTexture);
	this->iconTexture = texture;
    this->mamberName = mamberName;
}

RouletteMemberIcon::~RouletteMemberIcon() {

}

void RouletteMemberIcon::Initialize() {

}

void RouletteMemberIcon::Render() {
    if (this->iconTexture.expired()) return;

    const Vector2 drawPosition{ this->position.x - iconSize/2,this->position.y - iconSize/2 };

    // SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
    DrawGraph(drawPosition.x, drawPosition.y, *iconTexture.lock().get(), true);
    // SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void RouletteMemberIcon::Release() {

}