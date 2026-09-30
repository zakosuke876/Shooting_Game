#pragma once
#include <array>
#include "BgmType.h"

class SoundManager {
public:

	enum class SeType {
		Decide,
		Cursor,
		Explosion,
		Shot,
		Count
	};

	SoundManager();
	~SoundManager();
	SoundManager(const SoundManager&) = delete;
	SoundManager& operator = (const SoundManager&) = delete;
	void PlayBgm(BgmType bgmType, bool loop = true);
	void StopBgm();
	void PlaySe(SeType seType);

private:

	// 各シーンのBGMハンドル
	std::array<int, static_cast<int>(BgmType::Count)> bgmHandles{};

	// BgmTypeと同じ並びで対応させる
	static constexpr const char* BGM_PATHS[] = {"assets/bgm/TitleBgm.ogg", "assets/bgm/BattleBgm.ogg", "assets/bgm/ResultBgm.ogg", "assets/bgm/ShopBgm.ogg" };

	// 現在再生しているBGMタイプ
	BgmType currentBgm = BgmType::Silent;

	// 各SEハンドル
	std::array<int, static_cast<int>(SeType::Count)> seHandles = {};

	// SeTypeと同じ並びで対応させる
	static constexpr const char* SE_PATHS[] = { "assets/se/Decide.wav","assets/se/Cursor.wav", "assets/se/Explosion.wav", "assets/se/Shot.wav"};

	// 音量
	static constexpr int BGM_VOLUME = 128;
	static constexpr int SE_VOLUME = 150;

	// ショット音だけ個別で設定
	static constexpr int SHOT_VOLUME = 100;
};
