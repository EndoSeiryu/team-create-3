//----< インクルード >-----------------------------------------------------------
#include "Collision.h"

using namespace std;

// 衝突判定用の矩形を取得する関数
HIT_RECT Collision::createHIT_RECT(const VECTOR2& pos, const VECTOR2& hitSize)
{
	HIT_RECT rect;
	rect.LEFT_END  = pos.x - (hitSize.x * 0.5f);
	rect.RIGHT_END = pos.x + (hitSize.x * 0.5f);
	rect.UP_END    = pos.y - (hitSize.y * 0.5f);
	rect.DOWN_END  = pos.y + (hitSize.y * 0.5f);
	return rect;
}

// 矩形同士の衝突判定
bool Collision::hitCheckRect(const HIT_RECT& rect1, const HIT_RECT& rect2)
{
	if (rect1.RIGHT_END <= rect2.LEFT_END) // rect1がrect2より完全に左
	{
		return false;
	}
	else if (rect1.LEFT_END >= rect2.RIGHT_END) // rect1がrect2より完全に右
	{
		return false;
	}
	else if (rect1.DOWN_END <= rect2.UP_END) // rect1がrect2より完全に上
	{
		return false;
	}
	else if (rect1.UP_END >= rect2.DOWN_END) // rect1がrect2より完全に下
	{
		return false;
	}

	return true;
}
