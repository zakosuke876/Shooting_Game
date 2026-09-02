#include "DxLib.h"
#include "Game.h"

// プログラムは WinMain から始まります
int WINAPI WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow )
{
	
	{
		Game game;

		if (!game.Initialize()) return -1;

		game.Run();
	}

	return 0;
}
