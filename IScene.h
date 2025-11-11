#pragma once

class IScene {
protected:

	// void ChangeScene(std::string nextScene);
public:
	IScene() {}
	virtual ~IScene() {}

	virtual void Initialize() {}
	virtual void Update() {}
	virtual void Render() {}
	virtual void Release() {}
};