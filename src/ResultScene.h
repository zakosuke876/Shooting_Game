#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;
class SpriteManager;

// リザルト画面。今回のスコア・通貨・ハイスコアを表示する
class ResultScene : public SceneBase {
public:

	~ResultScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) override;
	void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const override;

private:

	// 見出し"RESULT"
	static constexpr int TITLE_LABEL_Y = 200;
	static constexpr int TITLE_FONT_SIZE = 32;

	// 情報行(スコア/ハイスコア/コイン)。BASE_Yを起点にSPACE刻みで並べる
	static constexpr int INFO_BASE_Y = 450;
	static constexpr int INFO_SPACE = 50;
	static constexpr int INFO_FONT_SIZE = 20;

	// 操作ガイドのY座標
	static constexpr int MANUAL_TEXT_Y = 650;

	static constexpr const char* MANUAL_TEXT = "Enter : 次へ";
};
