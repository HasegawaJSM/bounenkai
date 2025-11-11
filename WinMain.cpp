#include "DxLib.h"
#include "App.h"
#include "FpsManager.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	ChangeWindowMode(TRUE);
	SetWindowSizeChangeEnableFlag(FALSE, FALSE);
	if (SetGraphMode(1920, 980, 32) != DX_CHANGESCREEN_OK) return -1;
	SetWindowSize(1920, 980);

	if (DxLib_Init() < 0) return -1;

	FpsManager fps;
	App app;
	app.Initialize();

	while (ProcessMessage() == 0) {

		fps.Update();
		app.Update();

		ClearDrawScreen();
		int colorCode = 0xFFFFF0;
		int r = (colorCode >> 16) & 0xFF;
		int g = (colorCode >> 8) & 0xFF;
		int b = colorCode & 0xFF;
		DrawBox(0, 0, 1920, 980, GetColor(r,g,b), TRUE);

		app.Render();

		fps.Wait();
	}

	app.Release();

	DxLib_End();
	return 0;
}