#include "all.h"

int pause_state;
int pause_timer;
bool is_pausing;
Sprite* sprattackfont;
Sprite* sprbariafont;
Sprite* sprmaxhpfont;
Sprite* sprpausefont;
Sprite* spritemlistfont;
Sprite* sprpauseback;
Sprite* sprplayer_gage;
Sprite* sprboss_gage;
Sprite* sprbar;

void pause_init()
{
	pause_state = 0;
	pause_timer = 0;
}

void pause_deinit()
{
}

void pause_update()
{
	switch (pause_state)
	{
	case 0:
		//////// 初期設定 ////////
		is_pausing = false;
		sprattackfont = (sprite_load(L"./Data/Images/attack.png"));
		sprbariafont = (sprite_load(L"./Data/Images/baria.png"));
		sprmaxhpfont = (sprite_load(L"./Data/Images/maxhp.png"));
		sprpausefont = (sprite_load(L"./Data/Images/pause.png"));
		spritemlistfont = (sprite_load(L"./Data/Images/itemlist.png"));
		sprpauseback = (sprite_load(L"./Data/Images/copper_hud1.png"));
		sprplayer_gage = (sprite_load(L"./Data/Images/fill_plain_mana.png"));
		sprboss_gage = (sprite_load(L"./Data/Images/fill_plain_health.png"));
		sprbar = (sprite_load(L"./Data/Images/bar_plain_over.png"));
		pause_state++;
		/*fallthrough*/

	case 1:
		//////// パラメータの設定 ////////

		GameLib::setBlendMode(Blender::BS_ALPHA);

		pause_state++;
		/*fallthrough*/

	case 2:
		//////// 通常時 ////////

		//ポーズ画面に切り替える
		if (TRG(0) & PAD_UP) {
			is_pausing = !is_pausing;
			break;
		}
		if (is_pausing) {
			if (TRG(0) & PAD_TRG1)
			{
				break;
			}
			break;
		}

		break;
	}

	pause_timer++;
}

void pause_render()
{
	// 画面を塗りつぶす
	//GameLib::clear(1.0f, 1.0f, 1.0f);
	sprite_render(sprbar, 734, 834, 1.5f, 1.5f);
	sprite_render(sprbar, 10, 10, 1.5f, 1.5f);
	sprite_render(sprplayer_gage, 22, 22,1.5f,1.5f);      //ボスゲージ
	sprite_render(sprboss_gage, 746, 846,1.5f,1.5f);      //ボスゲージ

	//ポーズ中描画
	if (is_pausing)
	{
	sprite_render(sprpauseback, 0, 0);          //ポーズ画面背景
	sprite_render(sprpausefont, 160, 60);       //ポーズのフォント
	sprite_render(sprattackfont, 1250, 200);    //攻撃力フォント
	sprite_render(sprbariafont, 1250, 500);     //防御力フォント
	sprite_render(sprmaxhpfont, 1250, 800);     //最大HPフォント
	sprite_render(spritemlistfont, 500, 100);   //アイテム一覧フォント

	}

}

