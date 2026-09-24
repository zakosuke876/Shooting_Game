#pragma once
#include "InputManager.h"
#include "SceneManager.h"
#include "GameData.h"
#include "SaveSystem.h"
#include "MasterData.h"
#include "Random.h"
#include  "SpriteManager.h"

class Game {
public:

	void Run();

private:

	InputManager inputManager;
	SceneManager sceneManager;
	GameData gameData;
	SaveSystem saveSystem;
	MasterData masterData;
	Random random;
	SpriteManager spriteManager;
};

