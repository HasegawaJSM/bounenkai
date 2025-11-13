#include "Roulette.h"
#include "DxLib.h"

Roulette::Roulette(Vector2 position){
    this->position = position;
    this->ChangeState(STATE::IDLE);
}

Roulette::~Roulette(){

}

void Roulette::Initialize(){
    this->spinCount = 0;
    this->stopMemberName = "";
    this->ChangeState(STATE::SPIN);

    // 描画範囲を算出
    const Vector2 position = this->position;
    const float iconSize = memberIcons.empty() ? 0 : memberIcons.front()->GetIconSize();
    this->renderRect = Rect{ position.x - iconSize ,position.y + iconSize - iconSize / 2 ,position.x + iconSize ,position.y + iconSize + iconSize / 2 };
}

void Roulette::Update(){
    spinCount++;
    bool isStop = false;

    // 回転
    for (int i = 0; i < memberIcons.size();i++) {
        std::weak_ptr<RouletteMemberIcon> memberIcon = memberIcons[i];
        const float spinSpeed = 12;

         // 回転
         if (state == STATE::SPIN) {
            const float moveY = spinCount * spinSpeed;
            Vector2 position;
            position.x = this->position.x;
            const float iconSize = memberIcon.lock()->GetIconSize();
            int total = iconSize * memberIcons.size();
            position.y = this->position.y + ((int)(i * iconSize + moveY) % total);
            if (position.y < this->position.y) {
                position.y += total;
            }

            memberIcon.lock()->SetPosition(position);
         }

         // 停止
         if (state == STATE::STOP) {
             const float moveY = spinCount * spinSpeed;
             Vector2 position;
             position.x = this->position.x;
             const float iconSize = memberIcon.lock()->GetIconSize();
             int total = iconSize * memberIcons.size();
             position.y = this->position.y + ((int)(i * iconSize + moveY) % total);
             if (position.y < this->position.y) {
                 position.y += total;
             }
             
             if (std::abs(position.y - this->position.y - iconSize) < spinSpeed) {
                 position.y = this->position.y + iconSize;
                 isStop = true;
                 this->stopMemberName = members[i]->name;

                 // 重なり防止のため、他のアイコンは描画範囲外に移動
                 for (int index = 0; index < memberIcons.size(); index++) {
                     if (i == index) continue;
                     memberIcons[index]->SetPosition(Vector2(-iconSize,-iconSize));
                 }
             }
             memberIcon.lock()->SetPosition(position);
             if (isStop) break;
         }
    }

    if (isStop) {
        this->ChangeState(STATE::IDLE);
    }
}

void Roulette::Render(){
    // 外枠
    int colorCode = 0x000080;
    int r = (colorCode >> 16) & 0xFF;
    int g = (colorCode >> 8) & 0xFF;
    int b = colorCode & 0xFF;

    const Vector2 position = this->position;
    const Vector2 boxSize{150,300};
    const Rect box{position.x - (boxSize.x / 2),position.y ,position.x+(boxSize.x / 2) ,position.y + boxSize.y};
    DrawBox(box.left, box.top, box.right, box.bottom, GetColor(r,g,b), false);
    
    // ルーレット枠
    colorCode = 0x000080;
    r = (colorCode >> 16) & 0xFF;
    g = (colorCode >> 8) & 0xFF;
    b = colorCode & 0xFF;
    float frameSize= 115;
    const Rect frame{ position.x - (frameSize / 2),position.y + 42.5f,position.x + (frameSize / 2), position.y + frameSize +42.5f };
    DrawBox(frame.left, frame.top, frame.right, frame.bottom, GetColor(r, g, b), false);
    
    // ルーレット
    SetDrawArea(renderRect.left, renderRect.top, renderRect.right, renderRect.bottom);

    for (auto memberIcon: memberIcons) {
        memberIcon->Render();
    }

    int window_size_x, window_size_y;
    GetWindowSize(&window_size_x, &window_size_y);
    SetDrawArea(0, 0, window_size_x, window_size_y);

    // メンバー名
    if (this->state == STATE::IDLE) {
        SetFontSize(30);
        DrawFormatString(position.x -45, position.y + 175, GetColor(r, g, b), this->stopMemberName.c_str());
    }

    // チーム名
    SetFontSize(20);
    DrawFormatString(position.x - 55, position.y + 225, GetColor(r, g, b), "○○チーム");
}

void Roulette::Release(){

}

void Roulette::CreateRoulette(){
    for (auto member:this->members) {
        std::shared_ptr<RouletteMemberIcon> memberIcon = std::make_unique<RouletteMemberIcon>(member->iconTexturePath, member->name);

        const Vector2 iconInstancePosition = { position.x,position.y + memberIcons.size() * memberIcon->GetIconSize()};
        memberIcon->SetPosition(iconInstancePosition);
        memberIcons.push_back(memberIcon);
    }
}

void Roulette::Spin(){
    this->ChangeState(STATE::SPIN);
}

void Roulette::Stop(){
    this->ChangeState(STATE::STOP);
}

void Roulette::SetMembers(std::vector<std::shared_ptr<Member>>  members) {
    this->members = members;
    this->CreateRoulette();
}
