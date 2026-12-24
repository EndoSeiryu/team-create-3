#pragma once

//----< インクルード >-----------------------------------------------------------
#include "../GameLib/game_lib.h"
#include "Map.h"

// Stageクラス
class Stage
{
private: // privateメンバ変数
	Map map;

public: // publicメンバ関数
	// 初期化
	void Initialize();

	// 更新処理
	void Update();

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};

