//----< インクルード >-----------------------------------------------------------
#include "all.h"

//----< 変数 >-------------------------------------------------------------------
int game_state;
int game_timer;

Stage stage;

//--------------------------------------
//  初期設定
//--------------------------------------
void game_init()
{
    game_state = 0;
    game_timer = 0;

    stage.Initialize();
}

//--------------------------------------
//  終了処理
//--------------------------------------
void game_deinit()
{
    stage.Finalize();
}

//--------------------------------------
//  更新処理
//--------------------------------------
void game_update(float elapsedTime)
{
    switch (game_state)
    {
    case 0:
        ////////初期設定////////
        
        // コピーテスト
        game_state++;
        /*fallthrough*/

    case 1:
        ////////パラメータの設定////////
        
        
        game_state++;
        /*fallthrough*/

    case 2:
       stage.Update(elapsedTime);
        if (TRG(0) & PAD_START)
        {
            nextScene = SCENE_RESULT; break;
        }
        break;
    }
    

    game_timer++;
}

//--------------------------------------
//  描画処理
//--------------------------------------
void game_render()
{
    GameLib::clear(0, 0, 0);

    stage.Render();
}