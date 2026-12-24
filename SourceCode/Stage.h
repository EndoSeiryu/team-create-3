#pragma once

//----< インクルード >-----------------------------------------------------------
#include "../GameLib/game_lib.h"
#include "Map.h"
#include "Player.h"
#include "Camera.h"


// Stageクラス
class Stage
{
private: // privateメンバ変数
	Map map;
	Player player;
	Camera camera;

public: // publicメンバ関数
	// 初期化
	void Initialize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};

