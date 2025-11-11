#include "FpsManager.h"

FpsManager::FpsManager() {
	_startTime = 0;
	_countFram = 0;
	_currentFps = 0;
}

void FpsManager::Update() {
	if (_countFram == 0) {
		_startTime = GetNowCount();
	}
	if (_countFram == _averageFram) {
		int nowTime = GetNowCount();
		_currentFps = 1000.f / ((nowTime - _startTime) / (float)_averageFram);
		_countFram = 0;
		_startTime = nowTime;
	}
	_countFram++;
}

void FpsManager::Wait() {
	int tookTime = GetNowCount() - _startTime;
	int waitTime = _countFram * 1000 / _FPS - tookTime;
	if (waitTime > 0) {
		Sleep(waitTime);
	}
}