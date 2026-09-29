#pragma once
#include "InputManager.h"
#include "SceneManager.h"
#include "GameData.h"
#include "SaveSystem.h"
#include "MasterData.h"
#include "Random.h"
#include  "SpriteManager.h"
#include "SoundManager.h"

class Game {
public:

	void Run();

private:

	InputManager inputManager;
	SoundManager soundManager; // SoundManager は SceneManager が参照するので、先に宣言する
	SceneManager sceneManager{ soundManager };
	GameData gameData;
	SaveSystem saveSystem;
	MasterData masterData;
	Random random;
	SpriteManager spriteManager;
};

