//----< インクルード >-----------------------------------------------------------
#include "Map.h"
#include "common.h"
#include <fstream>

using namespace GameLib;
using namespace input;
using namespace std;
using json = nlohmann::json;

// コンストラクタ
Map::Map()
{
	LoadTest();
}

// Spriteの読み込み
void Map::sprLoad()
{
	// 解放
	sprRelease();
	// 読み込み
	for (size_t i = 0; i < tileSets.size(); ++i)
	{
		// string型をwstringに変換
		wstring Path(tileSets[i].imagePath.begin(), tileSets[i].imagePath.end());
		// wstringをconst wchar_t*に変換してsprite_load
		tileSets[i].sprite = sprite_load(Path.c_str());
	}
}

// Spriteの破棄
void Map::sprRelease()
{
	// 破棄処理
	for (size_t i = 0; i < tileSets.size(); ++i)
	{
		safe_delete(tileSets[i].sprite);
	}
}

// 描画関数
void Map::Render()
{
	for (size_t i = 0; i < layers.size(); ++i)
	{
		float brightness = 1.5f; // 明るさ
		if (layers[i].name == "Background")
		{
			brightness = 3.0f;
		}
		VECTOR4 color = { brightness,brightness,brightness,layers[i].opacity };
		
		if (layers[i].name == "Collision" || layers[i].visible == false)
		{
			continue;
		}
		for (size_t j = 0; j < layers[i].data.size(); ++j)
		{
			VECTOR2 texPos = { 0.0f,0.0f }; VECTOR2 texSize = { 0.0f,0.0f };

			int gid = layers[i].data[j];
			if (gid == 0) continue;
			
			int temp = GetTilesetIndex(gid);
			if (temp == -1) continue;
			
			pos = CalculationPos(j);
			texPos = CalculationTexPos(gid);

			texSize.x = tileSets[temp].tileWidth;
			texSize.y = tileSets[temp].tileHeight;

			if (tileSets[temp].sprite == nullptr) continue;
			sprite_render(tileSets[temp].sprite, pos.x, pos.y,
				scale.x, scale.y, texPos.x, texPos.y,
				texSize.x, texSize.y, pivot.x, pivot.y,
				ToRadian(0), color.x, color.y, color.z, color.w);
		}
	}
}

// Jsonファイルの読み込み
void Map::LoadTest()
{
	// ファイルを開く
	ifstream MapTestFile("Data/Maps/TestMap.json");

	// TestMapのデータ
	json TestData;
	
	if (MapTestFile.is_open()) // ファイルが開かれていたら
	{
		// 内臓データを読み込む
		MapTestFile >> TestData;
	
		// Map全体の情報
		TestMapWidth     = TestData["width"];
		TestMapHeight    = TestData["height"];
		TestTileWidth    = TestData["tilewidth"];
		TestTileHeight   = TestData["tileheight"];
		
		// タイルセットの数に合わせてvectorを確保
		tileSets.resize(TestData["tilesets"].size());

		// 各タイルセットの情報を取得
		for (size_t i = 0; i < tileSets.size(); ++i)
		{
			tileSets[i].tileWidth  = TestData["tilesets"][i]["tilewidth"];
			tileSets[i].tileHeight = TestData["tilesets"][i]["tileheight"];
			tileSets[i].tileNum	   = TestData["tilesets"][i]["tilecount"];
			tileSets[i].columns	   = TestData["tilesets"][i]["columns"];
			tileSets[i].firstGid   = TestData["tilesets"][i]["firstgid"];
			tileSets[i].imagePath  = TestData["tilesets"][i]["image"];
			// 読み込んだパスの先頭の三文字を引いて、./Data/を足す
			tileSets[i].imagePath = "./Data/" + tileSets[i].imagePath.substr(3);
		}

		// 再読み込み時の重複防止
		layers.clear();
		// 各レイヤーの情報を取得
		for (size_t i = 0; i < TestData["layers"].size(); ++i)
		{
			// tilelayerの情報だけ読み込む
			if (TestData["layers"][i]["type"] == "tilelayer")
			{
				Layers temp;
				temp.height  = TestData["layers"][i]["height"];
				temp.width	 = TestData["layers"][i]["width"];
				temp.name	 = TestData["layers"][i]["name"];
				temp.opacity = TestData["layers"][i]["opacity"];
				temp.visible = TestData["layers"][i]["visible"];
				temp.data	 = TestData["layers"][i]["data"].get<vector<int>>();
				layers.push_back(temp);
			}
		}
	}
	// 明示的にファイルを閉じる
	MapTestFile.close();
}

// タイルセットの添字を取得する関数
int Map::GetTilesetIndex(int gid)
{
	for (size_t i = 0; i < tileSets.size(); ++i)
	{
		if (gid >= tileSets[i].firstGid && gid < tileSets[i].firstGid + tileSets[i].tileNum)
		{
			return (int)i; // 添字を返す
		}
	}
	return -1; // 該当するタイルセットが見つからなければ-1を返す
}

// GIDから元画像の切り出し位置を求める関数
VECTOR2 Map::CalculationTexPos(int gid)
{
	// 元画像を割り出す
	int i = GetTilesetIndex(gid);

	// 無効な数値なら0を返す
	if (i == -1 || tileSets[i].columns == 0)
	{
		return { 0.0f,0.0f };
	}

	// tilesetのローカルIDを求める
	int localid = gid - tileSets[i].firstGid;

	// ローカルIDから元画像の切り出し位置を求める
	VECTOR2 texPos;
	texPos.x = (localid % tileSets[i].columns) * tileSets[i].tileWidth;
	texPos.y = (localid / tileSets[i].columns) * tileSets[i].tileHeight;
	
	return texPos;
}

// 描画位置を求める関数
VECTOR2 Map::CalculationPos(int index)
{
	if (TestMapWidth == 0)
	{
		return { 0.0f,0.0f };
	}

	VECTOR2 pos;
	pos.x = (index % TestMapWidth) * TestTileWidth;
	pos.y = (index / TestMapWidth) * TestTileHeight;

	return pos;
}
