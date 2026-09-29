#pragma once
#include <array>
#include "BgmType.h"

class SoundManager {
public:



	SoundManager();
	~SoundManager();
	void PlayBgm(BgmType bgmType, bool loop = true);
	void StopBgm();



private:

	// 各シーンのBGMハンドル
	std::array<int, static_cast<int>(BgmType::Count)> bgmHandles{};

	// BgmTypeと同じ並びで対応させる
	static constexpr const char* BGM_PATHS[] = {"assets/TitleBgm.ogg", "assets/BattleBgm.ogg", "assets/ResultBgm.ogg", "assets/ShopBgm.ogg" };

	// 現在再生しているBGMタイプ
	BgmType currentBgm = BgmType::Silent;
};
