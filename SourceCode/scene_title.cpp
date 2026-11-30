//----< インクルード >-----------------------------------------------------------
#include "all.h"

//----< 変数 >-------------------------------------------------------------------
int title_state;
int title_timer;

Sprite* sprCar;

//--------------------------------------
//  初期設定
//--------------------------------------
void title_init()
{
    title_state = 0;
    title_timer = 0;
}

//--------------------------------------
//  終了処理
//--------------------------------------
void title_deinit()
{
    safe_delete(sprCar);
}

//--------------------------------------
//  更新処理
//--------------------------------------
void title_update()
{
    switch (title_state)
    {
    case 0:
        //////// 初期設定 ////////
        title_state++;

        sprCar = sprite_load(L"./Data/Images/right.png");

        /*fallthrough*/

    case 1:
        //////// パラメータの設定 ////////
        title_state++;

        GameLib::setBlendMode(Blender::BS_ALPHA);

        /*fallthrough*/

    case 2:
        //////// 通常時 ////////
        if (TRG(0) & PAD_START)
        {
            nextScene = SCENE_GAME; break;
        }
        break;
        
    }

    title_timer++;
}

//--------------------------------------
//  描画処理
//--------------------------------------
void title_render()
{
    GameLib::clear(0.0f, 0.0f, 0.0f);
    sprite_render(sprCar, 200, 200);

    font::textOut(1, "GAME TITLE", 640, 360, 1.0f, 1.0f, 1.0f, 0, 0, 1.0f);

    if ((title_timer / 20) %2 == 0)
    {
        font::textOut(1, "PRESS ENTER", 220, 630, 1.0f, 1.0f);
    }
   
}