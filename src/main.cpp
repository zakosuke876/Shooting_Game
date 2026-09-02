#include "DxLib.h"
#include "Game.h"

// プログラムは WinMain から始まります
int WINAPI WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow )
{
	// 終了処理を確実に終わらせるため、{}で囲み、抜けた瞬間にデストラクタを走らせる
	{
		Game game;

		if (!game.Initialize()) return -1;

		game.Run();
	}

	return 0;
}
