#include "SceneManager.h"
#include "InputManager.h"
#include "TitleScene.h"
#include "BattleScene.h"
#include "ResultScene.h"
#include "ShopScene.h"
#include "Random.h"
#include "SoundManager.h"
#include "DxLib.h"

SceneManager::SceneManager(SoundManager& sm)
	: soundManager(sm)
{
	// 初期シーン(タイトル)を生成
	SceneChange(Scene::Title);
}

// 実体の見えるcpp側でデストラクタを定義する
SceneManager::~SceneManager() = default;

void SceneManager::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	Scene next = activeScene->Update(inputManager, gameData, masterData, random, soundManager);

	// Exitはゲーム終了
	if (next == Scene::Exit)
	{
		isGameFinished = true;
		return;
	}

	// 行き先が現在と違う時だけ遷移
	if (currentScene != next) SceneChange(next);
}

void SceneManager::Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const {

	activeScene->Draw(gameData, masterData, spriteManager);
}

void SceneManager::SceneChange(Scene nextScene) {

	// 他のシーンへ遷移
	currentScene = nextScene;

	// 次のシーンの実体を生成して差し替える(古い実体は自動で破棄される)
	activeScene = CreateScene(nextScene);

	// 新シーンが申告したBGMに切り替える(Silentは停止)
	BgmSetting setting = activeScene->GetBgm();

	if (setting.bgmType == BgmType::Silent)
	{
		soundManager.StopBgm();
	}
	else
	{
		soundManager.PlayBgm(setting.bgmType, setting.loop);
	}
}

// Scene enum から対応する具体シーンの実体を生成するファクトリ
std::unique_ptr<SceneBase> SceneManager::CreateScene(Scene scene) {

	switch (scene)
	{
		case Scene::Title:

			return std::make_unique<TitleScene>();


		case Scene::Battle:

			// BattleSceneのみSoundManagerが必要
			return std::make_unique<BattleScene>(soundManager);


		case Scene::Result:

			return std::make_unique<ResultScene>();


		case Scene::Shop:

			return std::make_unique<ShopScene>();
	}

	// 未対応のSceneが来た時の保険
	return std::make_unique<TitleScene>();
}
