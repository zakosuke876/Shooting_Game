#include <algorithm>
#include "ShopScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "SoundManager.h"
#include "GameConfig.h"
#include "DrawUtil.h"
#include "Color.h"
#include "DxLib.h"

// ショップ操作：↑↓で項目選択、Enterで購入、Escでタイトルへ戻る
Scene ShopScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) {

	// カーソル位置を保持
	int colIndex = currentCol;
	int rowIndex = currentRow;

	// ↑↓行移動 / ←→列移動
	if (inputManager.IsPressed(KEY_INPUT_UP))
	{
		currentRow--;
	}

	if (inputManager.IsPressed(KEY_INPUT_DOWN))
	{
		currentRow++;
	}

	if (inputManager.IsPressed(KEY_INPUT_LEFT))
	{
		currentCol--;
		currentCol = std::clamp(currentCol, 0, ColCount() - 1);
	}

	if (inputManager.IsPressed(KEY_INPUT_RIGHT))
	{
		currentCol++;
		currentCol = std::clamp(currentCol, 0, ColCount() - 1);
	}

	// 上下のはみだしと、短い列へ移った際のはみだしもまとめてクランプする
	currentRow = std::clamp(currentRow, 0, RowCount(currentCol) - 1);

	// カーソル位置が変わっていればSEを鳴らす
	// 両軸のクランプ後に判定。端でカーソルが動かないときに鳴らさない
	if (colIndex != currentCol || rowIndex != currentRow) soundManager.PlaySe(SoundManager::SeType::Cursor);

	// Enterキーで選択中の項目を購入
	if (inputManager.IsDecidePressed())
	{
		soundManager.PlaySe(SoundManager::SeType::Decide);
		BuyOrEquip(gameData, masterData);
	}

	// Escキーでタイトルへ
	if (inputManager.IsCancelPressed()) return Scene::Title;
	return Scene::Shop;
}

// 選択中の項目を、種類ごとに振り分けて購入する（最大レベル未満の時のみ）
void ShopScene::BuySelected(GameData& gameData, const MasterData& masterData) {

	switch (ItemAt(currentCol, currentRow))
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

		case ShopItem::Homing:
		{
			// 解放済みでない時だけ購入
			if (!gameData.IsHomingUnlocked())
			{
				gameData.BuyHomingUnlock(masterData.GetHomingCost());
			}

			break;
		}
			
		default:
	
			break;
	}
}

void ShopScene::Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const {

	backGround.Draw(spriteManager);

	SetFontSize(COIN_FONT_SIZE);
	DrawFormatString(COIN_X, COIN_Y, ColorWhite(), "COIN: %d", gameData.GetCurrency());
	SetFontSize(GameConfig::BASE_FONT_SIZE);

	// カーソル位置の項目を保持(説明・装備テキストで共用)
	ShopItem selected = ItemAt(currentCol, currentRow);

	// 外 = 列、内 = 行。列ごとに見出しを描き、各セルを配置。選択中(col/row一致)だけ強調色にする
	for (int col = 0; col < ColCount(); col++)
	{
		int colX = COL_BASE_X + (col * COL_WIDTH);

		DrawString(colX, SECTION_Y, ColTitle(col), ColorWhite());

		for (int row = 0; row < RowCount(col); row++)
		{
			DrawItemRow(ItemAt(col, row), colX, ITEM_BASE_Y + (row * ITEM_ROW_HEIGHT), col == currentCol && row == currentRow, gameData, masterData);
		}
	}

	// 選択項目の説明を表示
	DrawStringCentered(DESC_Y, Description(selected), ColorWhite());

	// 装備変更項目を選択している時だけ、装備中の弾の説明を表示
	if (selected == ShopItem::Equip)
	{
		DrawStringCentered(BULLET_MANUAL_Y, BulletManual(gameData), ColorWhite());
	}

	DrawStringCentered(MANUAL_TEXT_Y, MANUAL_TEXT, ColorWhite());
}

void ShopScene::DrawItemRow(ShopItem item, int x, int y, bool selected, const GameData& gameData, const MasterData& masterData) const {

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

		case ShopScene::ShopItem::Homing:

			name = "HOMING";
			unlocked = gameData.IsHomingUnlocked();
			cost = masterData.GetHomingCost();

			break;

		case ShopScene::ShopItem::Equip:

			name = "BULLET";

			break;

		default:

			break;
	}

	UpgradeCategory category = GetCategory(item);

	int color = SelectColor(selected);

	// カテゴリで表示を出し分け
	switch (category)
	{
		case UpgradeCategory::Level:
		{
			if (maxed)
			{
				DrawFormatString(x, y, color, "%s Lv:%d MAX", name, level + 1);
			}
			else
			{
				DrawFormatString(x, y, color, "%s Lv:%d (cost %d)", name, level + 1, cost);
			}

			break;
		}

		case UpgradeCategory::Unlock:
		{
			if (unlocked)
			{
				DrawFormatString(x, y, color, "%s UNLOCKED", name);
			}
			else
			{
				DrawFormatString(x, y, color, "%s (cost %d)", name, cost);
			}

			break;
		}

		case UpgradeCategory::Equip:

			DrawFormatString(x, y, color, "%s: %s", name, BulletName(gameData));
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
		case ShopItem::Homing:    return UpgradeCategory::Unlock;
		case ShopItem::Equip:     return UpgradeCategory::Equip;
		default: return UpgradeCategory::Level;
	}
}

void ShopScene::BuyOrEquip(GameData& gameData, const MasterData& masterData) {

	UpgradeCategory category = GetCategory(ItemAt(currentCol, currentRow));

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
		case GameData::CurrentAttackBullet::Homing:    return "HOMING";
		default:                                       return "";
	}
}

ShopScene::ShopItem ShopScene::ItemAt(int col, int row) const {

	return COLUMNS[col].items[row];
}

int ShopScene::ColCount() const {

	return static_cast<int>(std::size(COLUMNS));
}

int ShopScene::RowCount(int col) const {

	return COLUMNS[col].count;
}

const char* ShopScene::ColTitle(int col) const {

	return COLUMNS[col].title;	
}

const char* ShopScene::Description(ShopItem item) const {

	switch (item)
	{
		case ShopItem::Hp:        return "最大HPを増加";
		case ShopItem::ShotCount: return "同時発射弾数を増加";
		case ShopItem::Attack:    return "攻撃力を増加";
		case ShopItem::Penetrate: return "敵を貫通する弾を解放";
		case ShopItem::Homing:    return "敵を追尾する弾を解放(ショットは1方向に固定)";
		case ShopItem::Equip:     return "装備する弾を切り替え";
		default:                  return "";
	}
}

const char* ShopScene::BulletManual(const GameData& gameData) const {

	switch (gameData.GetAttackBullet())
	{
		case GameData::CurrentAttackBullet::Straight:  return "装備中：直進弾";
		case GameData::CurrentAttackBullet::Penetrate: return "装備中：貫通弾";
		case GameData::CurrentAttackBullet::Homing:    return "装備中：追尾弾(ショット1方向)";
		default:                                       return "";
	}
}

BgmSetting ShopScene::GetBgm() const {

	return { BgmType::Shop };
}
