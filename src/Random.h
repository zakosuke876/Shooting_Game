#pragma once
#include <random>

// 乱数を提供するクラス。mt19937エンジンを1個だけ保持し使い回す。
class Random {
public:

	// random_deviceで種を撒く（毎回違う）
	Random();

	// 種を指定：固定値で再現可能にする
	Random(unsigned seed);

	// min〜maxの整数を返す
	int GetRandomNum(int min, int max);

private:

	// 乱数エンジン本体（状態が大きいので1個を使い回す）
	std::mt19937 rng;
};
