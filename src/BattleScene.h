#pragma once
#include "SceneBase.h"
#include "Player.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "CollisionSystem.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;

// 戦闘シーン。プレイ中の各要素を統括し、進行とスコアを管理する
class BattleScene : public SceneBase {
public:

	~BattleScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData) override;
	void Draw(const GameData& gameData, const MasterData& masterData) const override;

private:

	static constexpr int SCORE_PER_ENEMY = 10;

	// 初期化処理をしたかどうか
	bool isInitialized = false;

	Player player;
	BulletManager bulletManager;
	EnemyManager enemyManager;
	CollisionSystem collisionSystem;
};
