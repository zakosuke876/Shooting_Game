#include "Game.h"
#include "DxLibApp.h"
#include "DxLib.h"


// プログラムは WinMain から始まります
int WINAPI WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow )
{
	DxLibApp app; // DxLib初期化(破棄は最後)
	if (!app.IsValid()) return -1;

	Game game; // ハンドル確保(破棄は先)
	game.Run();

	return 0;
}
