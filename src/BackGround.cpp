#include "Background.h"
#include "SpriteManager.h"
#include "DxLib.h"

void BackGround::Update() {

	scrollY += SCROLL_SPEED;

	// 1枚分流れたら戻す
	if (scrollY >= BG_HEIGHT) scrollY -= BG_HEIGHT;
}

void BackGround::Draw(const SpriteManager& spriteManager) const {

	int bgHandle = spriteManager.GetBgHandle();

	if (bgHandle == -1) return;

	// 2枚重ねてループさせる
	DrawGraph(0, static_cast<int>(scrollY), bgHandle, TRUE);
	DrawGraph(0, static_cast<int>(scrollY) - BG_HEIGHT, bgHandle, TRUE);
}
