#pragma once
#include "Scene.h"
#include <memory>

// 前方宣言
class InputManager;
class SceneBase;
class GameData;
class MasterData;
class Random;

// シーンの生成・切り替え・更新/描画の委譲を担う
class SceneManager {
public:

	SceneManager();
	~SceneManager();
	void Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random);
	void Draw(const GameData& gameData, const MasterData& masterData) const;
	
private:

	void SceneChange(Scene nextScene);
	std::unique_ptr<SceneBase> CreateScene(Scene scene);

	// 最初はTitle
	Scene currentScene = Scene::Title;

	// 現在のシーンをunique_ptrで所有。切り替え時に古い実体は自動破棄される
	std::unique_ptr<SceneBase> activeScene;
};
