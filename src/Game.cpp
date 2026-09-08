#include "Game.h"
#include "GameConfig.h"
#include "DxLib.h"

bool Game::Initialize() {
	
	//DxLib_Init の前に設定
	SetOutApplicationLogValidFlag(FALSE);
	ChangeWindowMode(TRUE);
	SetMainWindowText(GameConfig::WINDOW_TITLE);
	SetGraphMode(GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, GameConfig::COLOR_BIT);
	
	// 垂直同期待ちを切る(自前でfpsを制御するため)
	SetWaitVSyncFlag(FALSE);

	// 失敗したら中断
	if (DxLib_Init() == -1) return false;

	SetDrawScreen(DX_SCREEN_BACK);

	return true;
}

void Game::Run() {

	// 起動時にセーブデータを読み込む(無ければ初期値)
	saveSystem.Load(gameData);

	// 起動時にマスタデータを読み込む
	masterData.Load();

	// 60fps固定
	// 1フレームの目標時間(16,667μs)
	constexpr LONGLONG FRAME_MICRO_SEC = 1000000 / 60;

	// ゲームループ
	while (ProcessMessage() == 0)
	{
		// このフレームの開始時刻㎲で記録
		LONGLONG frameStart = GetNowHiPerformanceCount();

		inputManager.Update();
		ClearDrawScreen();
		sceneManager.Update(inputManager, gameData, masterData, random);
		sceneManager.Draw(gameData, masterData);
		ScreenFlip();

		// 目標時間まで待って1フレームを一定長に保つ
		LONGLONG wait = FRAME_MICRO_SEC - (GetNowHiPerformanceCount() - frameStart);

		if (wait > 0)
		{
			// 大半はスリープ、最後の1msだけ空ループで精度を出す
			int sleepMs = static_cast<int>((wait - 1000) / 1000);
			if (sleepMs > 0) WaitTimer(sleepMs);

			while (GetNowHiPerformanceCount() - frameStart < FRAME_MICRO_SEC) {}
		}
	}

	// 終了時に保存する
	saveSystem.Save(gameData);
}

Game::~Game() {

	DxLib_End();
}
