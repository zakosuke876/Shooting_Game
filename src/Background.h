#pragma once

// 前方宣言
class SpriteManager;

// 縦スクロールする背景。1枚のタイル画像を上下2枚で描き、無限ループさせる
class BackGround {
public:


	void Update();
	void Draw(const SpriteManager& spriteManager) const;

private:

	float scrollY = 0.0f;

	static constexpr float SCROLL_SPEED = 3.0f;

	// 画像の実ピクセル高さ
	static constexpr int BG_HEIGHT = 941;
};
