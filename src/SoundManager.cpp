#include "SoundManager.h"
#include "DxLib.h"

SoundManager::SoundManager() {

	for (int i = 0; i < static_cast<int>(BgmType::Count); i++)
	{
		bgmHandles[i] = LoadSoundMem(BGM_PATHS[i]);
	}
}

SoundManager::~SoundManager() {

	for (int i = 0; i < static_cast<int>(BgmType::Count); i++)
	{
		if (bgmHandles[i] != -1) DeleteSoundMem(bgmHandles[i]);
	}
}

void SoundManager::PlayBgm(BgmType type, bool loop) {

	if (currentBgm == type) return;

	StopBgm();

	PlaySoundMem(bgmHandles[static_cast<int>(type)], loop ? DX_PLAYTYPE_LOOP : DX_PLAYTYPE_BACK);

	currentBgm = type;
}

void SoundManager::StopBgm() {

	if (currentBgm == BgmType::Silent) return;

	StopSoundMem(bgmHandles[static_cast<int>(currentBgm)]);

	currentBgm = BgmType::Silent;
}
