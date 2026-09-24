#include "Game.h"
#include "DxLib.h"

void Game::Run() {

	// 起動時にセーブデータを読み込む(無ければ初期値)
	saveSystem.Load(gameData);

	// 起動時にマスタデータを読み込む
	masterData.Load();

	// 60fps固定
	// 1フレームの目標時間(16,667μs)
	constexpr LONGLONG FRAME_MICRO_SEC = 1000000 / 60;

	// ゲームループ
	while (ProcessMessage() == 0 && (!sceneManager.IsGameFinished()))
	{
		// このフレームの開始時刻㎲で記録
		LONGLONG frameStart = GetNowHiPerformanceCount();

		inputManager.Update();
		ClearDrawScreen();
		sceneManager.Update(inputManager, gameData, masterData, random);
		sceneManager.Draw(gameData, masterData, spriteManager);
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
