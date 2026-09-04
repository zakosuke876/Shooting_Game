#pragma once
#include "Scene.h"
#include <memory>

// 前方宣言
class InputManager;
class SceneBase;
class GameData;

class SceneManager {
public:

	SceneManager();
	~SceneManager();
	void Update(const InputManager& inputManager, GameData& gameData);
	void Draw(const GameData& gameData) const;
	
private:

	void SceneChange(Scene nextScene);
	std::unique_ptr<SceneBase> CreateScene(Scene scene);

	// 最初はTitle
	Scene currentScene = Scene::Title;

	std::unique_ptr<SceneBase> activeScene;
};
