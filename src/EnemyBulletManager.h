#pragma once
#include <array>
#include "EnemyBullet.h"

// 前方宣言
class Random;

// 敵の攻撃パターン。Boss・雑魚・Managerで共有する
enum class AttackPattern {
	Straight,  // まっすぐ(真下)
	Aimed,     // 発射時の自機方向へ
	Reflect,   // 壁に反射
	Count      // 末尾   
};

// 攻撃パターン→色を返す。弾と敵本体で同じ色に揃える
int GetPatternColor(AttackPattern pattern);

AttackPattern RandomAttackPattern(Random& random);

// 敵弾のオブジェクトプール。ボスと雑魚が共用する。
// 起動時に固定数を確保し、生存フラグで使いまわす。実行中に生成/破棄しない
class EnemyBulletManager {
public:


	void Update();
	void Draw() const;

	// 攻撃パターンから速度を決めて発射する。撃つ側はパターンと座標を渡すだけ
	void Fire(AttackPattern pattern, float fromX, float fromY, float targetX, float targetY, Random& random);

	// 衝突判定用にプール配列を参照で渡す
	auto& GetBullets() { return bullets; }

private:

	// 動き方・反射回数・色を弾へ渡す内部処理（Fireから呼ぶ）
	void ShootRequest(float startX, float startY, float startVX, float startVY, EnemyBulletPattern pattern, int startReflectCount, int color);

	// プールの最大同時弾数
	static constexpr int BULLET_MAX = 128;

	// 弾のスピード
	static constexpr float SHOT_SPEED = 6.0f;

	// 反射弾の横初速の乱数範囲。発射ごとに角度をばらけさせる
	// MINは1委譲にして真下への発射を防ぐ
	static constexpr int REFLECT_SHOT_SPEED_MIN_X = 2;
	static constexpr int REFLECT_SHOT_SPEED_MAX_X = 5;

	// 反射弾が反射する回数(定数+1回目の反射で消える)
	static constexpr int REFLECT_COUNT = 2;

	std::array<EnemyBullet, BULLET_MAX> bullets;
};
