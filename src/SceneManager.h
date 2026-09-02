#pragma once
#include "Scene.h"

// 前方宣言
class InputManager;

class SceneManager {
public:

	void Update(const InputManager& inputManager);
	void Draw() const;
	
private:

	void SceneChange(Scene nextScene);

	// 最初はTitle
	Scene currentScene = Scene::Title;
};
