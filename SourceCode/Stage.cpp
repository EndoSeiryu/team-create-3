//----< インクルード >-----------------------------------------------------------
#include "Stage.h"
using namespace std;

// 初期化
void Stage::Initialize()
{
	map.sprLoad();
	Player::LoadSprites();

	player.SetPos(VECTOR2(300.0f, 200.0f));            //開始位置(仮)
	camera.SetWorldSize(5000.0f, 1080.0f);             //マップの広さ(仮。mapから取れるならそれを渡す)
	camera.Reset(player.GetPos());
}

// 更新処理
void Stage::Update(float elapsedTime)
{
	map.Update();
	player.Update(elapsedTime);
	player.MoveX(elapsedTime);
	player.MoveY(elapsedTime);
	//仮の床
	const float groundY = 800.0f;
	if (player.GetPos().y > groundY) player.Landed(groundY);

	player.UpdateAnimation(elapsedTime);               //足場の判定の後
	camera.Update(elapsedTime, player.GetPos(), player.GetDirection(), player.GetVelocityY());
}

// 描画処理
void Stage::Render()
{
	map.Render();
	player.Render();
}

// 終了処理
void Stage::Finalize()
{
	map.sprRelease();
	Player::ReleaseSprites();
}
