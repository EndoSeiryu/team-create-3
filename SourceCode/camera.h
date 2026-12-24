#pragma once
#include "../GameLib/game_lib.h"

class Camera
{
public:
	void SetWorldSize(float worldW, float worldH);     //ステージの広さを指定
	void Reset(const VECTOR2& target);                 //ステージ開始時に一気に合わせる
	void Update(float elapsedTime, const VECTOR2& target, float dir, float velY);
	void Shake(float power, float time);               //カメラシェイク

private:
	void ClampToWorld();                               //ステージの外を映さない
	void Apply();                                      //GameLibのビューに反映

	VECTOR2 center = VECTOR2(0, 0);                    //カメラの中心(ワールド座標)
	float worldW = 0.0f, worldH = 0.0f;                //ステージの広さ

	//追従
	float followSpeed = 8.0f;							//大きいほど素早く追う
	float yOffset = 100.0f;								//プレイヤーを画面の少し下に置く
	float lookAhead = 150.0f;							//向いている方向の先読み(横)

	//縦の先読み
	float lookYThreshold = 200.0f;						//この速さ未満の縦移動は無視
	float lookAheadYRate = 0.15f;						//速度に対する先読みの割合
	float maxLookUp = 50.0f;							//上方向の先読みの上限
	float maxLookDown = 250.0f;							//下方向の先読みの上限

	//デッドゾーン
	float deadZoneW = 30.0f;							//中心から左右にこの幅まではカメラが動かない
	float deadZoneH = 100.0f;							//中心から上下にこの高さまではカメラが動かない

	//シェイク
	float shakePower = 0.0f;
	float shakeTimer = 0.0f;
};