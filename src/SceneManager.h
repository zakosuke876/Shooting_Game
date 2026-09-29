#pragma once
#include "Scene.h"
#include <memory>

// 前方宣言
class InputManager;
class SceneBase;
class GameData;
class MasterData;
class Random;
class SpriteManager;
class SoundManager;

// シーンの生成・切り替え・更新/描画の委譲を担う
class SceneManager {
public:

	SceneManager(SoundManager& sm);
	~SceneManager();
	void Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random);
	void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const;

	// ゲーム終了判定に使用する
	bool IsGameFinished() const { return isGameFinished; }
	
private:

	// BGM再生。Gameが所有する実体を参照で借りる
	SoundManager& soundManager;

	void SceneChange(Scene nextScene);
	std::unique_ptr<SceneBase> CreateScene(Scene scene);

	// 最初はTitle
	Scene currentScene = Scene::Title;

	// 現在のシーンをunique_ptrで所有。切り替え時に古い実体は自動破棄される
	std::unique_ptr<SceneBase> activeScene;

	// ゲーム終了要求フラグ
	bool isGameFinished = false;
};
