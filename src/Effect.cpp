#include "Effect.h"
#include "SpriteManager.h"
#include "DxLib.h"

void Effect::Update() {

	if (!isActive) return;

	// エフェクトのタイマーを進める
	timer++;

	SpriteManager::EffectTiming timing = SpriteManager::GetEffectTiming(effectType);

	// エフェクトの再生が終了したら非アクティブ状態にする
	if (timer >= timing.frameCount * timing.frameDuration) Deactivate();
}

// 経過フレームから今のコマを算出して描画(ループしない)
void Effect::Draw(const SpriteManager& spriteManager) const {

	if (!isActive) return;

	SpriteManager::EffectTiming timing = spriteManager.GetEffectTiming(effectType);

	int index = timer / timing.frameDuration;

	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, 0.0, spriteManager.GetEffectHandle(effectType, index), TRUE);
}

// 指定種類・座標で生成
void Effect::PlayEffect(EffectType type, float startX, float startY) {

	x = startX;
	y = startY;
	timer = 0;
	effectType = type;
	isActive = true;
}
