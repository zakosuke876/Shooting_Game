#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;
class GameData;

class ShopScene : public SceneBase {
public:

	~ShopScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData) override;
	void Draw(const GameData& gameData) const override;

private:

	// HPレベルアップにかかるコスト
	static constexpr int HP_UPGRADE_COST = 5;
};
