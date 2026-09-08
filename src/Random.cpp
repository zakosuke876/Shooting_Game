#include "Random.h"

Random::Random() : rng(std::random_device{}()) {}

Random::Random(unsigned seed) : rng(seed) {}

int Random::GetRandomNum(int min, int max) {

	std::uniform_int_distribution<int> random(min, max);

	return random(rng);
}
