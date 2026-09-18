#include "Game.h"
#include "DxLib.h"
#include "DxLibApp.h"

// プログラムは WinMain から始まります
int WINAPI WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow )
{
	DxLibApp app;
	if (!app.IsValid()) return -1;

	Game game;
	game.Run();

	return 0;
}
