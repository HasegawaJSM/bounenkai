#include "TeamBox.h"
#include "DxLib.h"

TeamBox::TeamBox(Vector2 position) {
    this->position = position;
    this->score = 0;

    memberIcon = std::make_unique<ScoreMemberIcon>();
    memberIcon->SetPosition(Vector2{ this->position.x ,this->position.y + memberIcon->GetIconSize()});
    memberIcon->SetTexture("FaceIcon");
}

void TeamBox::Initialize() {
    this->isStartDraw = false;
}

void TeamBox::Update() {

}

void TeamBox::Render() {
    // 外枠
    int colorCode = 0x000080;
    int r = (colorCode >> 16) & 0xFF;
    int g = (colorCode >> 8) & 0xFF;
    int b = colorCode & 0xFF;

    const Vector2 position = this->position;
    const Vector2 boxSize{ 150,300 };
    const Rect box{ position.x - (boxSize.x / 2),position.y ,position.x + (boxSize.x / 2) ,position.y + boxSize.y };
    DrawBox(box.left, box.top, box.right, box.bottom, GetColor(r, g, b), false);

    // アイコン枠
    colorCode = 0x000080;
    r = (colorCode >> 16) & 0xFF;
    g = (colorCode >> 8) & 0xFF;
    b = colorCode & 0xFF;
    float frameSize = 115;
    const Rect frame{ position.x - (frameSize / 2),position.y + 42.5f,position.x + (frameSize / 2), position.y + frameSize + 42.5f };
    DrawBox(frame.left, frame.top, frame.right, frame.bottom, GetColor(r, g, b), false);

    // アイコン
    memberIcon->Render();

    // スコア
    if (this->isStartDraw) {
        SetFontSize(30);
        DrawFormatString(position.x, position.y + 175, GetColor(r, g, b), std::to_string(score).c_str());
    }

    // チーム名
    SetFontSize(20);
    DrawFormatString(position.x-65, position.y + 225, GetColor(r, g, b), "○○チーム");
}

void TeamBox::Release() {

}

void TeamBox::SetScore(int score) {
    this->score = score;
}

void TeamBox::StartDraw() {
    this->isStartDraw = true;
}