#pragma once
#include "Scene.h"
#include "BgmType.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;
class SpriteManager;
class SoundManager;

// 全シーン共通の抽象基底。各シーンがUpdate/Drawを実装し、
// Updateの戻り値で次のシーンを返す。遷移をポリモーフィズムで表現
class SceneBase {
public:

	// 戻り値 = 次のシーン
	virtual Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) = 0;
	virtual void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const = 0;
	virtual ~SceneBase() = default;

	// このシーンで鳴らすBGMを申告する
	virtual BgmSetting GetBgm() const = 0;
};
