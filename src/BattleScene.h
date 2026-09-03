#pragma once
#include "SceneBase.h"
#include "Player.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "CollisionSystem.h"

// 前方宣言
class InputManager;

class BattleScene : public SceneBase {
public:

	~BattleScene() override = default;
	Scene Update(const InputManager& inputManager) override;
	void Draw() const override;

private:

	Player player;
	BulletManager bulletManager;
	EnemyManager enemyManager;
	CollisionSystem collisionSystem;
};
