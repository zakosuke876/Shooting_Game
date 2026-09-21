#include <iterator>
#include "WaveManager.h"
#include "EnemyManager.h"
#include "DxLib.h"

// 全終了なら何もしない。敵を湧かし終えていなければ湧かす。湧かし終わっていれば全滅で次のウェーブへ進める
void WaveManager::Update(EnemyManager& enemyManager) {

	// 全てのウェーブが終わっていれば処理しない
	if (IsAllWavesCleared()) return;

	if (!spawned)
	{
		const Wave& wave = WAVES[currentWave];

		for (int i = 0; i < wave.count; i++)
		{
			const SpawnEnemy& e = wave.enemies[i];
			enemyManager.Spawn(e.enemyType, e.x, e.y);
		}

		spawned = true;
		return;
	}

	if (!enemyManager.HasActiveEnemy())
	{
		currentWave++;
		spawned = false;
	}
}

// 最後のウェーブを過ぎたか
bool WaveManager::IsAllWavesCleared() const {

	return currentWave >= static_cast<int>(std::size(WAVES));
}
