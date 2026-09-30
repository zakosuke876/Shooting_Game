#include "SoundManager.h"
#include "DxLib.h"

SoundManager::SoundManager() {

	for (int i = 0; i < static_cast<int>(BgmType::Count); i++)
	{
		bgmHandles[i] = LoadSoundMem(BGM_PATHS[i]);

		// ロード直後にハンドルへ音量を設定
		ChangeVolumeSoundMem(BGM_VOLUME, bgmHandles[i]);
	}

	for (int i = 0; i < static_cast<int>(SeType::Count); i++)
	{
		seHandles[i] = LoadSoundMem(SE_PATHS[i]);
		ChangeVolumeSoundMem(SE_VOLUME, seHandles[i]);
	}

	// 個別に設定
	ChangeVolumeSoundMem(SHOT_VOLUME, seHandles[static_cast<int>(SeType::Shot)]);
}

SoundManager::~SoundManager() {

	for (int i = 0; i < static_cast<int>(BgmType::Count); i++)
	{
		if (bgmHandles[i] != -1) DeleteSoundMem(bgmHandles[i]);
	}
	
	for (int i = 0; i < static_cast<int>(SeType::Count); i++)
	{
		if (seHandles[i] != -1) DeleteSoundMem(seHandles[i]);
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

void SoundManager::PlaySe(SeType type) {
	
	// SEは重ねて鳴らすため停止せず再生
	PlaySoundMem(seHandles[static_cast<int>(type)], DX_PLAYTYPE_BACK);
}
