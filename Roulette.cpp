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
    this->ChangeState(STATE::SPIN);

    // •`‰æ”ÍˆÍ‚ðŽZo
    const Vector2 position = this->position;
    const float iconSize = memberIcons.empty() ? 0 : memberIcons.front()->GetIconSize();
    this->renderRect = Rect{ position.x - iconSize ,position.y + iconSize - iconSize / 2 ,position.x + iconSize ,position.y + iconSize + iconSize / 2 };
}

void Roulette::Update(){
    spinCount++;
    bool isStop = false;

    // ‰ñ“]
    for (int i = 0; i < memberIcons.size();i++) {
        std::weak_ptr<RouletteMemberIcon> memberIcon = memberIcons[i];
        const float spinSpeed = 12;

         // ‰ñ“]
         if (state == STATE::SPIN) {
            const float moveY = spinCount * spinSpeed;
            Vector2 position;
            position.x = this->position.x;
            const float iconSize = memberIcon.lock()->GetIconSize();
            position.y = this->position.y + (i * iconSize) + moveY;
            
            while (position.y >= this->position.y + iconSize * memberIcons.size()) {
                position.y -= this->position.y ;
            }
            memberIcon.lock()->SetPosition(position);
         }

         // ’âŽ~
         if (state == STATE::STOP) {
             const float moveY = spinCount * spinSpeed;
             Vector2 position;
             position.x = this->position.x;
             const float iconSize = memberIcon.lock()->GetIconSize();
             position.y = this->position.y + (i * iconSize) + moveY;
             if ( (int)std::abs(moveY) % (int)iconSize <= spinSpeed) {
                 position.y = this->position.y + (i * iconSize) + moveY - ((int)moveY % (int)iconSize);
                 isStop = true;
             }

             while (position.y >= this->position.y + iconSize * memberIcons.size()) {
                 position.y -= this->position.y;
             }
             memberIcon.lock()->SetPosition(position);
         }
    }

    if (isStop) {
        this->ChangeState(STATE::IDLE);
    }
}

void Roulette::Render(){
    // ŠO˜g
    int colorCode = 0x000080;
    int r = (colorCode >> 16) & 0xFF;
    int g = (colorCode >> 8) & 0xFF;
    int b = colorCode & 0xFF;

    const Vector2 position = this->position;
    const Vector2 boxSize{150,300};
    const Rect box{position.x - (boxSize.x / 2),position.y ,position.x+(boxSize.x / 2) ,position.y + boxSize.y};
    DrawBox(box.left, box.top, box.right, box.bottom, GetColor(r,g,b), false);
    
    // ƒ‹[ƒŒƒbƒg˜g
    colorCode = 0x000080;
    r = (colorCode >> 16) & 0xFF;
    g = (colorCode >> 8) & 0xFF;
    b = colorCode & 0xFF;
    float frameSize= 115;
    const Rect frame{ position.x - (frameSize / 2),position.y + 42.5f,position.x + (frameSize / 2), position.y + frameSize +42.5f };
    DrawBox(frame.left, frame.top, frame.right, frame.bottom, GetColor(r, g, b), false);
    
    // ƒ‹[ƒŒƒbƒg
    SetDrawArea(renderRect.left, renderRect.top, renderRect.right, renderRect.bottom);

    for (auto memberIcon: memberIcons) {
        memberIcon->Render();
    }

    int window_size_x, window_size_y;
    GetWindowSize(&window_size_x, &window_size_y);
    SetDrawArea(0, 0, window_size_x, window_size_y);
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
