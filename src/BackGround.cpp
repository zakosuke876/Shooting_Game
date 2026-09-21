#include "Background.h"
#include "DxLib.h"

#include "Logger.h"

// 画像を読み込む
BackGround::BackGround() {

	bgHandle = LoadGraph(BG_PATH);

	if (bgHandle == -1) return;

	int w = 0;
	GetGraphSize(bgHandle, &w, &bgHeight);
}

// 画像を解放
BackGround::~BackGround() {

	if (bgHandle == -1) return;

	DeleteGraph(bgHandle);
}

void BackGround::Update() {

	if (bgHandle == -1) return;

	scrollY += SCROLL_SPEED;

	// 1枚分流れたら戻す
	if (scrollY >= bgHeight) scrollY -= bgHeight;
}

void BackGround::Draw() const {

	if (bgHandle == -1) return;

	// 2枚重ねてループさせる
	DrawGraph(0, static_cast<int>(scrollY), bgHandle, TRUE);
	DrawGraph(0, static_cast<int>(scrollY) - bgHeight, bgHandle, TRUE);
}
