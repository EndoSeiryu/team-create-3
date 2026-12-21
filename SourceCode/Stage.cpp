//----< インクルード >-----------------------------------------------------------
#include "Stage.h"

using namespace std;

// 初期化
void Stage::Initialize()
{
	map.sprLoad();
}

// 更新処理
void Stage::Update()
{
	map.Update();
}

// 描画処理
void Stage::Render()
{
	map.Render();
}

// 終了処理
void Stage::Finalize()
{
	map.sprRelease();
}
