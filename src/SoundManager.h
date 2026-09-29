#pragma once
#include <array>
#include "BgmType.h"

class SoundManager {
public:

	enum class SeType {
		Decide,
		Cursor,
		Explosion,
		Count
	};

	SoundManager();
	~SoundManager();
	void PlayBgm(BgmType bgmType, bool loop = true);
	void StopBgm();
	void PlaySe(SeType seType);

private:

	// 各シーンのBGMハンドル
	std::array<int, static_cast<int>(BgmType::Count)> bgmHandles{};

	// BgmTypeと同じ並びで対応させる
	static constexpr const char* BGM_PATHS[] = {"assets/TitleBgm.ogg", "assets/BattleBgm.ogg", "assets/ResultBgm.ogg", "assets/ShopBgm.ogg" };

	// 現在再生しているBGMタイプ
	BgmType currentBgm = BgmType::Silent;

	// 各SEハンドル
	std::array<int, static_cast<int>(SeType::Count)> seHandles = {};

	// SeTypeと同じ並びで対応させる
	static constexpr const char* SE_PATHS[] = { "assets/Decide.wav","assets/Cursor.wav", "assets/Explosion.wav"};
};
