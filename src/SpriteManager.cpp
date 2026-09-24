#include "SpriteManager.h"
#include "DxLib.h"

SpriteManager::SpriteManager() : playerHandle(LoadGraph(PLAYER_PATH))
{
}

SpriteManager::~SpriteManager() {

	if (playerHandle == -1) return;

	DeleteGraph(playerHandle);
}
