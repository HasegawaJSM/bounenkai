#pragma once
#include	"DxLib.h"
#include	"math.h"

class FpsManager
{
	int _startTime;
	int _countFram;
	float _currentFps;
	const int _averageFram = 60;
	const int _FPS = 60;

public:
	FpsManager();
	void Update();
	void Wait();
};