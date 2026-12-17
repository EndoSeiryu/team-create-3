#pragma once

//----< インクルード >-----------------------------------------------------------
#include "../GameLib/game_lib.h"

//------< 構造体 >---------------------------------------------------------------
struct HIT_RECT // 衝突判定用の矩形構造体
{
    float LEFT_END;  // 矩形の左端
    float RIGHT_END; // 矩形の右端
    float UP_END;    // 矩形の上端
    float DOWN_END;  // 矩形の下端
};

// Collisionクラス
class Collision
{
public:
    // 衝突判定用の矩形を取得する関数
    static HIT_RECT createHIT_RECT(
        const VECTOR2& pos, const VECTOR2& hitSize);

    // 矩形同士の衝突判定
    static bool hitCheckRect(
        const HIT_RECT& rect1, const HIT_RECT& rect2);
};