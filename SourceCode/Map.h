#pragma once

//----< インクルード >-----------------------------------------------------------
#include "nlohmann/json.hpp"
#include "../GameLib/game_lib.h"
#include <vector>
#include "Collision.h"

// Mapクラス
class Map
{
private: // private構造体
	//タイルセット情報の構造体
	struct TileSet
	{
		int				 tileWidth	= 0;	   // タイルの横幅
		int				 tileHeight = 0;	   // タイルの縦幅
		int				 tileNum	= 0;	   // タイルセット内の総タイル枚数
		int				 columns	= 0;	   // タイルセットの横方向の枚数
		int				 firstGid	= 0;	   // タイルセットの開始ID
		std::string		 imagePath;			   // 画像のパス
		GameLib::Sprite* sprite		= nullptr; // タイルセットの画像
	};

	// レイヤー情報の構造体
	struct Layers
	{
		int				 height  = 0;	 // レイヤーの縦幅
		int				 width	 = 0;	 // レイヤーの横幅
		std::string		 name;			 // レイヤー名
		std::vector<int> data;			 // Gid
		float			 opacity = 1.0f; // 不透明度
		bool			 visible = true; // 表示非表示の管理
	};

	// カスタムプロパティ情報の構造体
	struct Property
	{
		std::string		name;  // プロパティ名
		std::string		type;  // データ型
		nlohmann::json  value; // 設定値
	};

	// オブジェクト情報の構造体
	struct Object
	{
		std::string name;				  // オブジェクト名
		std::string type;				  // オブジェクトの種類
		float		posX   = 0.0f;		  // X座標
		float		posY   = 0.0f;		  // Y座標
		float		width  = 0.0f;		  // 幅
		float		height = 0.0f;		  // 高さ
		std::vector<Property> properties; // プロパティを管理するメンバ変数
	};

	// オブジェクトレイヤーの構造体
	struct ObjLayers
	{
		std::string name;			 // レイヤー名
		std::vector<Object> objects; // オブジェクト情報の配列
	};

	// タイル範囲用の構造体
	struct TileRange
	{
		int left;	// 左端の列番号
		int right;	// 右端の列番号
		int top;	// 上端の行番号
		int bottom; // 下端の行番号
	};

private: // privateメンバ変数
	int mapWidth   = 0; // Mapの横幅
	int mapHeight  = 0; // Mapの縦幅
	int tileWidth  = 0; // タイルの横幅
	int tileHeight = 0; // タイルの縦幅

	// 描画用変数
	VECTOR2 pos = { 0.0f,0.0f }; // 描画位置
	VECTOR2 scale = { 1.0f,1.0f }; // スケール
	VECTOR2 pivot = { 0.0f,0.0f }; // 基準点

	// タイルセットを管理するメンバ変数
	std::vector<TileSet> tileSets;

	// レイヤー情報を管理するメンバ変数
	std::vector<Layers> layers;

	// 複数のオブジェクトレイヤーを管理するメンバ変数
	std::vector<ObjLayers> objLayers;

public: // publicメンバ関数
	// コンストラクタ
	Map();

	// Spriteの読み込み
	void sprLoad();

	// Spriteの破棄
	void sprRelease();

	// 更新処理
	void Update();

	// 描画
	void Render();

	// マップとの当たり判定を行う関数
	bool HitCheckMap(const HIT_RECT& rect) const;

	// プレイヤーの初期位置を取得
	VECTOR2 GetPlayerSpawn() const;

	// 敵の配置情報を取得
	std::vector<Object> GetEnemyObjects() const;

	// トラップの配置情報を取得
	std::vector<Object> GetTrapObjects() const;

	// jsonファイルの読み込み
	void Load(const std::string& path);

private: // privateメンバ関数
	// タイルセットの添字を取得する関数
	int GetTilesetIndex(int gid) const;

	// GIDから元画像の切り出し位置を求める関数
	VECTOR2 CalculationTexPos(int gid) const;

	// 描画位置を求める関数
	VECTOR2 CalculationPos(int index) const;

	// タイルの矩形を作成する関数
	HIT_RECT CreateTileRect(int index) const;

	// Collisionレイヤーの配列番号を取得する関数
	int GetCollisionLayerIndex() const;

	// 矩形がマップ上のどのマスに重なっているかを求める関数
	TileRange GetTileRange(const HIT_RECT& rect) const;

	// 指定したレイヤーの配列番号を取得
	int GetObjectLayerIndex(const std::string& name) const;
};
