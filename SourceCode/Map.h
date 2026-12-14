#pragma once

//----< インクルード >-----------------------------------------------------------
#include "nlohmann/json.hpp"
#include "../GameLib/game_lib.h"
#include <vector>

// Mapクラス
class Map
{
private:
	// jsonファイルの読み込み
	void LoadTest();

	// タイルセットの添字を取得する関数
	int GetTilesetIndex(int gid);

	// GIDから元画像の切り出し位置を求める関数
	VECTOR2 CalculationTexPos(int gid);

	// 描画位置を求める関数
	VECTOR2 CalculationPos(int index);

	//タイルセット情報の構造体
	struct TileSet
	{
		int tileWidth = 0;				   // タイルの横幅
		int tileHeight = 0;				   // タイルの縦幅
		int tileNum = 0;				   // タイルセット内の総タイル枚数
		int columns = 0;				   // タイルセットの横方向の枚数
		int firstGid = 0;				   // タイルセットの開始ID
		std::string imagePath;			   // 画像のパス
		GameLib::Sprite* sprite = nullptr; // タイルセットの画像
	};

	// レイヤー情報の構造体
	struct Layers
	{
		int height = 0;			    // レイヤーの縦幅
		int width = 0;			    // レイヤーの横幅
		std::string name;			// レイヤー名
		std::vector<int> data;		// Gid
		float opacity = 1.0f;		// 不透明度
		bool visible = true;		// 表示非表示の管理
	};

public:
	// コンストラクタ
	Map();

	// Spriteの読み込み
	void sprLoad();

	// Spriteの破棄
	void sprRelease();

	// 描画
	void Render();

private:
	int TestMapWidth;	  // Mapの横幅
	int TestMapHeight;	  // Mapの縦幅
	int TestTileWidth;	  // タイルの横幅
	int TestTileHeight;	  // タイルの縦幅

	// 描画用変数
	VECTOR2 pos	  = { 0.0f,0.0f }; // 描画位置
	VECTOR2 scale = { 1.0f,1.0f }; // スケール
	VECTOR2 pivot = { 0.0f,0.0f }; // 基準点

	// タイルセットを管理するメンバ変数
	std::vector<TileSet> tileSets;

	// レイヤー情報を管理するメンバ変数
	std::vector<Layers> layers;
};

