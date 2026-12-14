#pragma once

//----< インクルード >-----------------------------------------------------------
#include "nlohmann/json.hpp"
#include "../GameLib/game_lib.h"

class Map
{
private:
	// jsonファイルの読み込み
	void LoadTest();

public:
	// コンストラクタ
	Map();

	void Render();

private:
	int TestWidth;
	int TestHeight;
};

