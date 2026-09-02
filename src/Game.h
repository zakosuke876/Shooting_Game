#pragma once
#include "InputManager.h"
#include "SceneManager.h"

class Game {
public:

	bool Initialize();
	~Game();
	void Run();

private:

	InputManager inputManager;
	SceneManager sceneManager;
};

