#include "Game.h"
#include "DxLib.h"
#include "GameConfig.h"

bool Game::Initialize() {
	
	//DxLib_Init の前に設定
	SetOutApplicationLogValidFlag(FALSE);
	ChangeWindowMode(TRUE);
	SetMainWindowText(GameConfig::WINDOW_TITLE);
	SetGraphMode(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, GameConfig::COLOR_BIT);

	// 失敗したら中断
	if (DxLib_Init() == -1) return false;

	SetDrawScreen(DX_SCREEN_BACK);

	return true;
}

void Game::Run() {

	// ゲームループ
	while (ProcessMessage() == 0)
	{
		inputManager.Update();
		ClearDrawScreen();
		sceneManager.Update(inputManager);
		sceneManager.Draw();
		ScreenFlip();
	}
}

Game::~Game() {

	DxLib_End();
}
