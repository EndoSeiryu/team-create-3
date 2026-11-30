//必要なファイルをインクルード
#include "all.h"

int curScene = SCENE_NONE;
int nextScene = SCENE_TITLE;

//WinMain 関数を記述する
int APIENTRY wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int)
{
	//ゲームライブラリの初期設定
	GameLib::init(L"自分でプロジェクトを作成", SCREEN_W, SCREEN_H, true);

	//ゲームループ
	while (GameLib::gameLoop())
	{
		// シーン切り替え処理
		if (curScene != nextScene)
		{
			// 現在のシーンに応じた終了処理
			switch (curScene)
			{
			case SCENE_TITLE:
				title_deinit();
				break;

			case SCENE_GAME:
				game_deinit();
				break;

			case SCENE_RESULT:
				result_deinit();
				break;
			}

			// 次のシーンに応じた初期設定処理
			switch (nextScene)
			{
			case SCENE_TITLE:
				title_init();
				break;

			case SCENE_GAME:
				game_init();
				break;

			case SCENE_RESULT:
				result_init();
				break;
			}

			// nextSceneがcurSceneになる
			curScene = nextScene;
		}
		// 入力を更新する
		input::update();

		// 現在のシーンに応じた更新・描画処理
		switch (curScene)
		{
		case SCENE_TITLE:
			title_update();
			title_render();
			break;

		case SCENE_GAME:
			game_update();
			game_render();
			break;

		case SCENE_RESULT:
			result_update();
			result_render();
			break;
		}
	// デバッグ用文字列の表示
		debug::display(1, 1, 1, 1, 1);

		//画面を描画
		GameLib::present(1, 0);
	}

	// 現在のシーンに応じた終了処理を行う
	switch (curScene)
	{
	case SCENE_TITLE:
		title_deinit();
		break;

	case SCENE_GAME:
		game_deinit();
		break;

	case SCENE_RESULT:
		result_deinit();
		break;
	}

	// オーディオの終了処理
	audio_deinit();

	//ゲームライブラリの終了処理
	GameLib::uninit();

	//戻り値は０
	return 0;
}