#pragma once

// 縦スクロールする背景。1枚のタイル画像を上下2枚で描き、無限ループさせる
class BackGround {
public:

	BackGround();
	~BackGround();
	void Update();
	void Draw() const;

private:

	int bgHandle = -1;

	int bgHeight = -1;

	float scrollY = 0.0f;

	static constexpr float SCROLL_SPEED = 3.0f;
	static constexpr const char* BG_PATH = "assets/bg.png";
};
