#pragma once
#include <memory>
#include <vector>
#include "BaseCore.h"
#include "Member.h"
#include "RouletteMemberIcon.h"

class Roulette
{
	enum STATE {
		IDLE,
		SPIN,
		STOP,
	};
private:
	Vector2 position;
	Rect renderRect;
	STATE state;
	int spinCount;

	std::vector<std::shared_ptr<Member>> members;
	std::vector<std::shared_ptr<RouletteMemberIcon>> memberIcons;
	
	std::string stopMemberName;

	void CreateRoulette();
	void ChangeState(STATE state) { this->state = state; }
public:
	Roulette(Vector2 position);
	~Roulette();

	void Initialize();
	void Update();
	void Render();
	void Release();

	void Spin();
	void Stop();

	void SetMembers(std::vector<std::shared_ptr<Member>> members);
};