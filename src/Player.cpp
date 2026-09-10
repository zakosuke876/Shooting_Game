#include <algorithm>
#include "Player.h"
#include "InputManager.h"
#include "Dxlib.h"

void Player::Update(const InputManager& inputManager) {
	
	// WASDキーで自機の移動
	if (inputManager.IsDown(KEY_INPUT_W)) y -= SPEED; // 上移動。DxLibはY軸が下向き
	if (inputManager.IsDown(KEY_INPUT_S)) y += SPEED; // 下移動
	if (inputManager.IsDown(KEY_INPUT_A)) x -= SPEED;
	if (inputManager.IsDown(KEY_INPUT_D)) x += SPEED;

	ClampPosition();
}

void Player::Draw() const {

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(HALF_BODY), GetColor(255, 255, 255), TRUE);

	// 画面下に残HP表示
	DrawFormatString(300, 700, GetColor(255, 255, 255), "残HP : %d", hp);
}

void Player::TakeDamage(int damage) {

	hp -= damage;
}

// 強化レベルから最大HPを決める(基準 + レベル×増分)
void Player::ApplyHpLevel(int level) {

	hp = BASE_HP + (level * HP_PER_LEVEL);
}

// 強化レベルから同時発射数を決める(基準 + レベル×増分)
void Player::ApplyShotLevel(int level) {

	shotCount = BASE_SHOT_COUNT + (level * SHOT_COUNT_PER_LEVEL);
}

void Player::ClampPosition() {

	// 半径分だけ内側に制限し、自機が画面外へはみ出さないようにする
	x = std::clamp(x, HALF_BODY, GameConfig::SCREEN_WIDTH - HALF_BODY);
	y = std::clamp(y, HALF_BODY, GameConfig::SCREEN_HEIGHT - HALF_BODY);
}
