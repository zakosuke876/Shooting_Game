#include "Effect.h"
#include "SpriteManager.h"
#include "DxLib.h"

void Effect::Update() {

	if (!isActive) return;

	// 爆発エフェクトのタイマーを進める
	timer++;

	// 爆発エフェクトの再生が終了したら非アクティブ状態にする
	if (timer >= SpriteManager::EXPLOSION_FRAME_COUNT *
		SpriteManager::EXPLOSION_FRAME_DURATION) Deactivate();
}

// 経過フレームから今のコマを算出して描画(ループしない)
void Effect::Draw(const SpriteManager& spriteManager) const {

	if (!isActive) return;

	int index = timer / spriteManager.GetExplosionFrameDuration();

	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, 0.0, spriteManager.GetExplosionHandle(index), TRUE);
}

// 指定座標で再生を開始する
void Effect::PlayExplosion(float startX, float startY) {

	x = startX;
	y = startY;
	timer = 0;
	isActive = true;
}
