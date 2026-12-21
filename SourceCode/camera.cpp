#include "camera.h"
#include "common.h"
#include <cmath>
#include <cstdlib>

using namespace GameLib;

//ワールドの大きさを指定
void Camera::SetWorldSize(float w, float h)
{
	worldW = w;
	worldH = h;
}

//リセット
void Camera::Reset(const VECTOR2& target)
{
	center = VECTOR2(target.x, target.y - yOffset);
	ClampToWorld();
	Apply();
}

//追従など、更新処理(Update → 足場の判定 → UpdateAnimation の後に呼ぶ)
void Camera::Update(float elapsedTime, const VECTOR2& target, float dir, float velY)
{
	//縦の先読み(Y軸は下がプラス:落下中は下、上昇中は上を映す)
	float lookY = 0.0f;
	if (velY > lookYThreshold)       lookY = (velY - lookYThreshold) * lookAheadYRate;
	else if (velY < -lookYThreshold) lookY = (velY + lookYThreshold) * lookAheadYRate;
	if (lookY > maxLookDown) lookY = maxLookDown;
	if (lookY < -maxLookUp)   lookY = -maxLookUp;

	//見たい位置(先読みを含む)
	VECTOR2 focus(target.x + dir * lookAhead, target.y - yOffset + lookY);

	//デッドゾーン:見たい位置が範囲内なら、今のcenterのまま動かさない
	VECTOR2 goal = center;
	if (focus.x > center.x + deadZoneW)      goal.x = focus.x - deadZoneW;
	else if (focus.x < center.x - deadZoneW) goal.x = focus.x + deadZoneW;

	if (focus.y > center.y + deadZoneH)      goal.y = focus.y - deadZoneH;
	else if (focus.y < center.y - deadZoneH) goal.y = focus.y + deadZoneH;

	//フレームレートに依存しない補間     1.0f - expf(-速さ * dt)
	float t = 1.0f - expf(-followSpeed * elapsedTime);
	center.x += (goal.x - center.x) * t;
	center.y += (goal.y - center.y) * t;

	ClampToWorld();

	if (shakeTimer > 0.0f) shakeTimer -= elapsedTime;
	Apply();
}

//カメラシェイク(揺れの強さと時間は呼ぶときに指定)
void Camera::Shake(float power, float time)
{
	shakePower = power;
	shakeTimer = time;
}

//ステージの端で止める
void Camera::ClampToWorld()
{
	float scale = view::getScale();
	float halfW = SCREEN_W * 0.5f / scale;
	float halfH = SCREEN_H * 0.5f / scale;

	//横
	if (worldW <= halfW * 2)
	{
		center.x = worldW * 0.5f;              //ステージが画面より狭いなら中央に固定
	}
	else
	{
		if (center.x < halfW)           center.x = halfW;            //左端
		if (center.x > worldW - halfW)  center.x = worldW - halfW;   //右端
	}

	//縦
	if (worldH <= halfH * 2)
	{
		center.y = worldH * 0.5f;
	}
	else
	{
		if (center.y < halfH)           center.y = halfH;            //上端
		if (center.y > worldH - halfH)  center.y = worldH - halfH;   //下端
	}
}

//centerをGameLibのビューに反映する(シェイク中は表示だけずらす)
void Camera::Apply()
{
	VECTOR2 c = center;
	if (shakeTimer > 0.0f)       //centerは変えず、表示用のcだけをずらす
	{
		c.x += ((rand() % 201) - 100) / 100.0f * shakePower;    //-shakePower 〜 +shakePower
		c.y += ((rand() % 201) - 100) / 100.0f * shakePower;
	}
	view::setCenter(c);
}