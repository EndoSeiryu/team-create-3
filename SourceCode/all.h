// インクルードガード
#ifndef ALL_H
#define ALL_H

// 必要なファイルのインクルード
// システムやライブラリのヘッダーファイルは上の方へ
#include "../GameLib/game_lib.h"

// 共通で使われるようなヘッダー
#include "common.h"

// 個々のヘッダーファイルは下の方へ
#include "scene_title.h"
#include "scene_game.h"
#include "scene_result.h"
#include "audio.h"
#include "Collision.h"
#include "Stage.h"
#include "Map.h"
#include "player.h"

using namespace GameLib;
using namespace input;
// インクルードガード終了
#endif //ALL_H