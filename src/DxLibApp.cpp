#include "DxLibApp.h"
#include "GameConfig.h"
#include "DxLib.h"

DxLibApp::DxLibApp() {

	//DxLib_Init の前に設定
	SetOutApplicationLogValidFlag(FALSE);
	ChangeWindowMode(TRUE);
	SetMainWindowText(GameConfig::WINDOW_TITLE);
	SetGraphMode(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, GameConfig::COLOR_BIT);

	// 垂直同期待ちを切る(自前でfpsを制御するため)
	SetWaitVSyncFlag(FALSE);

	// 失敗したら中断
	if (DxLib_Init() == -1) return;

	initialized = true;

	SetDrawScreen(DX_SCREEN_BACK);
}

DxLibApp::~DxLibApp() {

	DxLib_End();
}
