#include <algorithm>
#include <cmath>
#include "Player.h"
#include "InputManager.h"
#include "BulletManager.h"
#include "SpriteManager.h"
#include "SoundManager.h"
#include "Color.h"
#include "Dxlib.h"

Player::Player(SoundManager& sm)
	: soundManager(sm)
{
	x = GameConfig::SCREEN_WIDTH / 2;
	y = GameConfig::SCREEN_HEIGHT / 2;

	hp = BASE_HP;
}

void Player::Update(const InputManager& inputManager, BulletManager& bulletManager) {
	
	// 経過フレームを進める。間隔に達したら頭打ち
	if (shotTimer < SHOT_INTERVAL) shotTimer++;

	// 無敵の残り時間を進める
	if (invincibleTimer > 0) invincibleTimer--;

	// 噴射アニメのタイマーを進める
	thrusterTimer++;

	// HPバーアニメのタイマーを進める
	hpBarTimer++;

	// WASDキーで自機の移動
	if (inputManager.IsDown(KEY_INPUT_W)) y -= SPEED; // 上移動。DxLibはY軸が下向き
	if (inputManager.IsDown(KEY_INPUT_S)) y += SPEED; // 下移動
	if (inputManager.IsDown(KEY_INPUT_A)) x -= SPEED;
	if (inputManager.IsDown(KEY_INPUT_D)) x += SPEED;

	ClampPosition();

	// スペースを押している間は発射(実際に撃てるかはFire内で判定)
	if (inputManager.IsDown(KEY_INPUT_SPACE)) Fire(bulletManager);
}

// HPゲージ→噴射→機体の順に描画する
void Player::Draw(const SpriteManager& spriteManager) const {

	if (!IsDead())
	{
		int index = 0;

		// HPが満タンの場合
		if (hp == maxHp)
		{
			// タイマーからコマ番号を算出
			index = (hpBarTimer / spriteManager.GetHpBarFrameDuration()) % spriteManager.GetHpBarGlowCycleCount();

			if (index >= spriteManager.GetHpBarGlowFrameCount()) index = spriteManager.GetHpBarFullFrame();
		}
		else // HPが最大未満の場合
		{
			// 現HPが最大HPの何割か計算
			float ratio = (maxHp > 0) ? static_cast<float>(hp) / maxHp : 0.0f;

			// どれだけ減ったか(近い整数に丸める)
			index = static_cast<int>(std::round(spriteManager.GetHpBarFullFrame() + (1 - ratio) * (spriteManager.GetHpBarEmptyFrame() - spriteManager.GetHpBarFullFrame())));

			// 範囲制限
			index = std::clamp(index, spriteManager.GetHpBarFullFrame(), spriteManager.GetHpBarEmptyFrame());
		}

		// HPバーを描画
		DrawExtendGraph(HP_BAR_DRAW_X, HP_BAR_DRAW_Y, HP_BAR_DRAW_X + HP_BAR_DRAW_WIDTH, HP_BAR_DRAW_Y + HP_BAR_DRAW_HEIGHT, spriteManager.GetHpBarHandle(index), TRUE);
	}


	SetFontSize(HP_BAR_LABEL_FONT_SIZE);
	DrawString(HP_BAR_DRAW_X - HP_BAR_LABEL_MARGIN_X, HP_BAR_DRAW_Y + HP_BAR_LABEL_OFFSET_Y, HP_BAR_LABEL, ColorWhite());
	SetFontSize(GameConfig::BASE_FONT_SIZE);

	// 無敵中はBLINK_TIMEごとに点滅
	if (IsInvincible() && (invincibleTimer / BLINK_TIME) % 2 == 0) return;

	DrawThruster(spriteManager);

	// 中心原点で自機スプライトを噴射の上に描画
	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, 0.0, spriteManager.GetPlayerHandle(), TRUE);
}

// 機体の後ろにジェット噴射をループ再生
void Player::DrawThruster(const SpriteManager& spriteManager) const {

	// タイマーからコマ番号を算出
	int index = (thrusterTimer / spriteManager.GetThrusterFrameDuration()) % spriteManager.GetThrusterFrameCount();

	// 左右2つの噴射口に同じコマを描画
	DrawRotaGraph(static_cast<int>(x - THRUSTER_OFFSET_X), static_cast<int>(y + THRUSTER_OFFSET_Y), 1.0, 0.0, spriteManager.GetThrusterHandle(index), TRUE);
	DrawRotaGraph(static_cast<int>(x + THRUSTER_OFFSET_X), static_cast<int>(y + THRUSTER_OFFSET_Y), 1.0, 0.0, spriteManager.GetThrusterHandle(index), TRUE);
}

void Player::TakeDamage(int damage) {

	// 無敵中はダメージを無効化
	if (IsInvincible()) return;

	hp -= damage;

	// 無敵開始
	invincibleTimer = INVINCIBLE_TIME;
}

// 強化レベルから最大HPを決める(基準 + レベル×増分)
void Player::ApplyHpLevel(int level) {

	hp = BASE_HP + (level * HP_PER_LEVEL);
	maxHp = hp;
}

// 強化レベルから同時発射数を決める(基準 + レベル×増分)
void Player::ApplyShotLevel(int level) {

	shotCount = BASE_SHOT_COUNT + (level * SHOT_COUNT_PER_LEVEL);
}

// 強化レベルから攻撃力を決める(基準 + レベル×増分)
void Player::ApplyAttackLevel(int level) {

	attack = BASE_ATTACK + (level * ATTACK_PER_LEVEL);
}

// 装備中の弾の挙動を設定する
void Player::ApplyBulletPattern(PlayerBulletPattern pattern) {

	currentPattern = pattern;
}

void Player::ClampPosition() {

	// 半径分だけ内側に制限し、自機が画面外へはみ出さないようにする
	x = std::clamp(x, HALF_BODY, GameConfig::SCREEN_WIDTH - HALF_BODY);
	y = std::clamp(y, HALF_BODY, GameConfig::SCREEN_HEIGHT - HALF_BODY);
}

// 発射間隔に達していれば、現在の方向数で弾を撃つ
void Player::Fire(BulletManager& bulletManager) {

	// まだ間隔が経っていなければ撃たない
	if (!CanFire()) return;

	// 追尾弾は自動照準で強力なため発射方向を1方向に固定。それ以外の弾はレベルを参照
	int shotWayCount = (currentPattern == PlayerBulletPattern::Homing) ? 1 : shotCount;

	bulletManager.ShootRequest(x, y, shotWayCount, currentPattern, attack);
	soundManager.PlaySe(SoundManager::SeType::Shot);
	ResetTimer();
}
