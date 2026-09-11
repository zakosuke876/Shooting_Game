#include <algorithm>
#include "ShopScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "DxLib.h"

// ショップ操作：↑↓で項目選択、Enterで購入、SPACEでタイトルへ戻る
Scene ShopScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	const int itemCount = static_cast<int>(ShopItem::Count);

	// ↑↓でカーソル移動。端で反対側へループ
	if (inputManager.IsPressed(KEY_INPUT_UP))
	{
		currentIndex = (currentIndex - 1 + itemCount) % itemCount;
	}

	if (inputManager.IsPressed(KEY_INPUT_DOWN))
	{
		currentIndex = (currentIndex + 1) % itemCount;
	}

	// Enterキーで選択中の項目を購入
	if (inputManager.IsPressed(KEY_INPUT_RETURN)) BuySelected(gameData, masterData);

	// Spaceでタイトルへ
	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Title;
	return Scene::Shop;
}

// 選択中の項目を、種類ごとに振り分けて購入する（最大レベル未満の時のみ）
void ShopScene::BuySelected(GameData& gameData, const MasterData& masterData) {

	switch (static_cast<ShopItem>(currentIndex))
	{
	case ShopItem::Hp:
	{
		int hpLevel = gameData.GetHpLevel();

		// 最大レベル未満の時だけ購入
		if (!masterData.IsHpMaxed(hpLevel))
		{
			gameData.BuyHpUpgrade(masterData.GetHpCost(hpLevel));
		}

		break;
	}

	case ShopItem::ShotCount:
	{
		int shotLevel = gameData.GetShotLevel();

		// 最大レベル未満の時だけ購入
		if (!masterData.IsShotMaxed(shotLevel))
		{
			gameData.BuyShotUpgrade(masterData.GetShotCost(shotLevel));
		}

		break;
	}

	case ShopItem::Attack:
	{
		int shotLevel = gameData.GetAttackLevel();

		// 最大レベル未満の時だけ購入
		if (!masterData.IsAttackMaxed(shotLevel))
		{
			gameData.BuyAttackUpgrade(masterData.GetAttackCost(shotLevel));
		}

		break;
	}

	default:

		break;
	}
}

void ShopScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	const int itemCount = static_cast<int>(ShopItem::Count);

	DrawFormatString(600, 350, GetColor(255, 255, 255), "COIN: %d", gameData.GetCurrency());

	for (int i = 0; i < itemCount; i++)
	{
		DrawItemRow(static_cast<ShopItem>(i), ITEM_BASE_Y + i * ITEM_ROW_HEIGHT, i == currentIndex, gameData, masterData);
	}
}

void ShopScene::DrawItemRow(ShopItem item, int y, bool selected, const GameData& gameData, const MasterData& masterData) const {

	const char* name = "";
	int level = 0;
	bool maxed = false;
	int cost = 0;

	switch (item)
	{
		case ShopScene::ShopItem::Hp:

			name = "HP";
			level = gameData.GetHpLevel();
			maxed = masterData.IsHpMaxed(level);
			if (!maxed) cost = masterData.GetHpCost(level);

			break;


		case ShopScene::ShopItem::ShotCount:

			name = "SHOT";
			level = gameData.GetShotLevel();
			maxed = masterData.IsShotMaxed(level);
			if (!maxed) cost = masterData.GetShotCost(level);

			break;

		case ShopScene::ShopItem::Attack:

			name = "ATTACK";
			level = gameData.GetAttackLevel();
			maxed = masterData.IsAttackMaxed(level);
			if (!maxed) cost = masterData.GetAttackCost(level);

			break;

		default:

			break;
	}

	int color = selected ? GetColor(255, 255, 0) : GetColor(255, 255, 255);

	if (maxed)
	{
		DrawFormatString(ITEM_X, y, color, "%s Lv:%d MAX", name, level);
	}
	else
	{
		DrawFormatString(ITEM_X, y, color, "%s Lv:%d (cost %d)", name, level, cost);
	}
}
