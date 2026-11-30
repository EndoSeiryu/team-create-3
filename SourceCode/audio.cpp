#include "all.h"

void audio_init()
{
	// 音楽の読み込み
	music::load(0, L"./Data/Musics/bgm_maoudamashii_8bit29.wav");

	sound::load(0, L"./Data/Sounds/system.xwb");    // メニューなどのSE
	sound::load(1, L"./Data/Sounds/stage1.xwb");    // ステージ用のSE
}

void audio_deinit()
{
	// 音楽を全て解放
	music::clear();
}