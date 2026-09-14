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
	//if (inputManager.IsPressed(KEY_INPUT_RETURN)) BuySelected(gameData, masterData);

	// Enterキーで選択中の項目を購入
	if (inputManager.IsPressed(KEY_INPUT_RETURN)) BuyOrEquip(gameData, masterData);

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
		int attackLevel = gameData.GetAttackLevel();

		// 最大レベル未満の時だけ購入
		if (!masterData.IsAttackMaxed(attackLevel))
		{
			gameData.BuyAttackUpgrade(masterData.GetAttackCost(attackLevel));
		}

		break;
	}

	case ShopItem::Penetrate:
	{
		// 解放済みでない時だけ購入
		if (!gameData.IsPenetrateUnlocked())
		{
			gameData.BuyPenetrateUnlock(masterData.GetPenetrateCost());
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
	bool unlocked = false;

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

		case ShopScene::ShopItem::Penetrate:

			name = "PENETRATE";
			unlocked = gameData.IsPenetrateUnlocked();
			cost = masterData.GetPenetrateCost();

			break;

		case ShopScene::ShopItem::Equip:

			name = "BULLET";

			break;

		default:

			break;
	}

	UpgradeCategory category = GetCategory(item);

	int color = selected ? GetColor(255, 255, 0) : GetColor(255, 255, 255);

	// カテゴリで表示を出し分け
	switch (category)
	{
		case UpgradeCategory::Level:
		{
			if (maxed)
			{
				DrawFormatString(ITEM_X, y, color, "%s Lv:%d MAX", name, level);
			}
			else
			{
				DrawFormatString(ITEM_X, y, color, "%s Lv:%d (cost %d)", name, level, cost);
			}

			break;
		}

		case UpgradeCategory::Unlock:
		{
			if (unlocked)
			{
				DrawFormatString(ITEM_X, y, color, "%s UNLOCKED", name);
			}
			else
			{
				DrawFormatString(ITEM_X, y, color, "%s (cost %d)", name, cost);
			}

			break;
		}

		case UpgradeCategory::Equip:

			DrawFormatString(ITEM_X, y, color, "%s: %s", name, BulletName(gameData));
	}	
}

// 各項目が「レベル型か解放(アンロック)型か」を返す。
ShopScene::UpgradeCategory ShopScene::GetCategory(ShopItem item) const {

	switch (item)
	{
		case ShopItem::Hp:        return UpgradeCategory::Level;
		case ShopItem::ShotCount: return UpgradeCategory::Level;
		case ShopItem::Attack:    return UpgradeCategory::Level;
		case ShopItem::Penetrate: return UpgradeCategory::Unlock;
		case ShopItem::Equip:     return UpgradeCategory::Equip;
		default: return UpgradeCategory::Level;
	}
}

void ShopScene::BuyOrEquip(GameData& gameData, const MasterData& masterData) {

	UpgradeCategory category = GetCategory(static_cast<ShopItem>(currentIndex));

	switch (category)
	{
		case UpgradeCategory::Level:

			BuySelected(gameData, masterData);

			break;


		case UpgradeCategory::Unlock:
			
			BuySelected(gameData, masterData);

			break;


		case UpgradeCategory::Equip:

			gameData.SetBullet();

			break;
	}
}

const char* ShopScene::BulletName(const GameData& gameData) const {

	auto bullet = gameData.GetAttackBullet();

	switch (bullet)
	{
		case GameData::CurrentAttackBullet::Straight:  return "STRAIGHT";
		case GameData::CurrentAttackBullet::Penetrate: return "PENETRATE";
		default:                                       return "";
	}
}
