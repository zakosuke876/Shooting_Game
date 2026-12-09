#include "TitleScene.h"
#include "InputManager.h"
#include "MasterData.h"
#include "SoundManager.h"
#include "GameConfig.h"
#include "DrawUtil.h"
#include "Color.h"
#include "DxLib.h"

#include "GameData.h"

Scene TitleScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) {

	const int itemCount = static_cast<int>(MenuButton::Count);

	if (inputManager.IsPressed(KEY_INPUT_UP))
	{
		currentIndex = (currentIndex - 1 + itemCount) % itemCount;

		// 循環メニューなので押下 = 必ず選択が変わる。無条件でSEを鳴らす
		soundManager.PlaySe(SoundManager::SeType::Cursor);
	}

	if (inputManager.IsPressed(KEY_INPUT_DOWN))
	{
		currentIndex = (currentIndex + 1) % itemCount;
		soundManager.PlaySe(SoundManager::SeType::Cursor);
	}

	// 決定時、選択中の項目に応じた遷移先を返す
	if (inputManager.IsDecidePressed())
	{
		soundManager.PlaySe(SoundManager::SeType::Decide);

		// 選択に応じてモードを記録してからBattleへ
		switch (static_cast<MenuButton>(currentIndex))
		{
			case MenuButton::Endless:

				gameData.SelectEndless();

				return Scene::Battle;

			case MenuButton::Stage1:

				gameData.SelectStage(1);

				return Scene::Battle;
			
			case MenuButton::Stage2:

				gameData.SelectStage(2);

				return Scene::Battle;
			
			case MenuButton::Shop: return Scene::Shop;
			case MenuButton::Exit: return Scene::Exit;
		}
	}

	// 未決定のフレームはタイトルに留まる
	return Scene::Title;
}

void TitleScene::Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const {

	backGround.Draw(spriteManager);

	const int buttonCount = static_cast<int>(MenuButton::Count);

	SetFontSize(TITLE_LABEL_FONT_SIZE);
	DrawStringCentered(TITLE_LABEL_Y, TITLE_LABEL, ColorWhite());

	// 各項目を1行ずつ、選択中(i == currentIndex)を強調して描画
	for (int i = 0; i < buttonCount; i++)
	{
		DrawMenuRow(i, MENU_BUTTON_Y + (MENU_SPACE * i), i == currentIndex);
	}

	// 既定サイズへ戻し他シーンへ影響させない
	SetFontSize(GameConfig::BASE_FONT_SIZE);

	DrawStringCentered(MANUAL_TEXT_Y, MANUAL_TEXT, ColorWhite());
}

// num = 描く項目、selected = それが選択中か。numでラベル・selectedで色を決める
void TitleScene::DrawMenuRow(int num, int y, bool selected) const {

	const char* name = "";

	switch (static_cast<MenuButton>(num))
	{
		case MenuButton::Endless:
			
			name = "ENDLESS";

			break;

		case MenuButton::Stage1:

			name = "STAGE1";

			break;

		case MenuButton::Stage2:

			name = "STAGE2";

			break;

		case MenuButton::Shop:

			name = "SHOP";

			break;

		case MenuButton::Exit:

			name = "EXIT";

			break;
	}

	int color = SelectColor(selected);

	SetFontSize(MENU_FONT_SIZE);

	DrawStringCentered(y, name, color);

	SetFontSize(GameConfig::BASE_FONT_SIZE);
}

BgmSetting TitleScene::GetBgm() const {

	return { BgmType::Title };
}
