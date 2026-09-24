#pragma once

// 前方宣言
class Random;

// 敵の攻撃パターン。Boss・雑魚・Managerで共有する
enum class AttackPattern {
	Straight,  // まっすぐ(真下)
	Aimed,     // 発射時の自機方向へ
	Reflect,   // 壁に反射
	Count      // 末尾   
};

int GetPatternColor(AttackPattern pattern);

AttackPattern RandomAttackPattern(Random& random);
