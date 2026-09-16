#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;

class ShopScene : public SceneBase {
public:

	~ShopScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) override;
	void Draw(const GameData& gameData, const MasterData& masterData) const override;

private:

	enum class ShopItem {
		Hp,
		ShotCount,
		Attack,
		Penetrate,
		Equip,
		Count
	};

	enum class UpgradeCategory {
		Level,
		Unlock,
		Equip
	};

	void BuySelected(GameData& gameData, const MasterData& masterData);

	void DrawItemRow(ShopItem item, int y, bool selected, const GameData& gameData, const MasterData& masterData) const;

	UpgradeCategory GetCategory(ShopItem item) const;

	void BuyOrEquip(GameData& gameData, const MasterData& masterData);

	const char* BulletName(const GameData& gameData) const;

	// 選択中の項目
	int currentIndex = 0;

	static constexpr int ITEM_X = 200;

	static constexpr int ITEM_BASE_Y = 120;

	static constexpr int ITEM_ROW_HEIGHT = 50;
};

