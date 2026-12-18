//----< インクルード >-----------------------------------------------------------
#include "Map.h"
#include "common.h"
#include <fstream>
#include <cmath>

using namespace GameLib;
using namespace input;
using namespace std;
using json = nlohmann::json;

// コンストラクタ
Map::Map()
{
	Load("Data/Maps/TestMap.json");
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

// 更新処理
void Map::Update()
{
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

			texSize.x = static_cast<float>(tileSets[temp].tileWidth);
			texSize.y = static_cast<float>(tileSets[temp].tileHeight);

			if (tileSets[temp].sprite == nullptr) continue;
			sprite_render(tileSets[temp].sprite, pos.x, pos.y,
				scale.x, scale.y, texPos.x, texPos.y,
				texSize.x, texSize.y, pivot.x, pivot.y,
				ToRadian(0), color.x, color.y, color.z, color.w);
		}
	}
}

// マップとの当たり判定を行う関数
bool Map::HitCheckMap(const HIT_RECT& rect) const
{
	// Collisionレイヤーの配列番号を取得
	int layernum = GetCollisionLayerIndex();
	// 配列番号が-1の場合はfalseを返す
	if (layernum == -1) return false;
	
	// 判定対象のタイル範囲を取得
	TileRange tr = GetTileRange(rect);
	// 二重for文で行・列を走査
	for (int y = tr.top; y <= tr.bottom; ++y)
	{
		for (int x = tr.left; x <= tr.right; ++x)
		{
			// 行・列番号から一次元配列の番号を求める
			int index = y * mapWidth + x;

			// GIDを求める
			int gid = layers[layernum].data[index];
			// GIDが0の場合はcontinue
			if (gid == 0) continue;

			// タイルの矩形を作成
			HIT_RECT rect2 = CreateTileRect(index);
			// 矩形同士の当たり判定
			if (Collision::hitCheckRect(rect, rect2))
			{
				// 衝突していればtrue
				return true;
			}
		}
	}

	// すべての対象タイルと衝突しなかった場合
	return false;
}

// プレイヤーの初期位置を取得
VECTOR2 Map::GetPlayerSpawn() const
{
	// レイヤーの配列番号を取得
	int temp = GetObjectLayerIndex("Spawn");
	// 戻り値が-1なら{0.0f, 0.0f}を返す
	if (temp == -1) return { 0.0f, 0.0f };

	// レイヤー内のオブジェクトを探索
	for (size_t i = 0; i < objLayers[temp].objects.size(); ++i)
	{
		// オブジェクト名がPlayerSpawnと一致したら
		if (objLayers[temp].objects[i].name == "PlayerSpawn")
		{
			// posXとposYを返す
			return { objLayers[temp].objects[i].posX,objLayers[temp].objects[i].posY };
		}
	}
	// 見つからなければ{0.0f, 0.0f}を返す
	return { 0.0f, 0.0f };
}

// 敵の配置情報を取得
std::vector<Map::Object> Map::GetEnemyObjects() const
{
	// レイヤーの配列番号を取得
	int temp = GetObjectLayerIndex("Enemy");
	// 戻り値が-1なら空のvectorを返す
	if (temp == -1) return {};

	// 該当するレイヤーのobjectsをそのまま返す
	return objLayers[temp].objects;
}

// トラップの配置情報を取得
std::vector<Map::Object> Map::GetTrapObjects() const
{
	// レイヤーの配列番号を取得
	int temp = GetObjectLayerIndex("Trap");
	// 戻り値が-1なら空のvectorを返す
	if (temp == -1) return {};

	// 該当するレイヤーのobjectsをそのまま返す
	return objLayers[temp].objects;

}

// Jsonファイルの読み込み
void Map::Load(const string& path)
{
	// ファイルを開く
	ifstream mapFile(path);

	// ファイルを開けなかったら
	if (mapFile.is_open() == false) return;

	// TestMapのデータ
	json mapData;
	try
	{
		// 内臓データを読み込む
		mapFile >> mapData;
	}
	catch(const json::exception& e)
	{
		// JSONの読み込みに失敗したら終了
		return;
	}
	
	// JSON内に必要な項目が存在するか確認
	if (!mapData.contains("width") || !mapData.contains("height") ||
		!mapData.contains("tilewidth") || !mapData.contains("tileheight")||
		!mapData.contains("tilesets") || !mapData.contains("layers")) return;

	// データ型の確認
	if (!mapData["width"].is_number_integer() || !mapData["height"].is_number_integer() ||
		!mapData["tilewidth"].is_number_integer() || !mapData["tileheight"].is_number_integer() ||
		!mapData["tilesets"].is_array() || !mapData["layers"].is_array()) return;

	// サイズの確認
	if (mapData["width"].get<int>() <= 0 || mapData["height"].get<int>() <= 0 ||
		mapData["tilewidth"].get<int>() <= 0 || mapData["tileheight"].get<int>() <= 0) return;

	// 一時保存変数の追加
	int tempMapWidth   = 0;
	int tempMapHeight  = 0;
	int tempTileWidth  = 0;
	int tempTileHeight = 0;
	vector<TileSet>   tempTileSets;
	vector<Layers>	  tempLayers;
	vector<ObjLayers> tempObjLayers;

	try
	{
		// Map全体の情報
		tempMapWidth = mapData["width"];
		tempMapHeight = mapData["height"];
		tempTileWidth = mapData["tilewidth"];
		tempTileHeight = mapData["tileheight"];

		// タイルセットの数に合わせてvectorを確保
		tempTileSets.resize(mapData["tilesets"].size());

		// JSONファイルの親フォルダのパスを取得
		size_t lastSlashPos = path.find_last_of("/\\");
		string parentPath	= path.substr(0, lastSlashPos + 1);

		if (lastSlashPos != string::npos)
		{
			parentPath = path.substr(0, lastSlashPos + 1);
		}

		// 各タイルセットの情報を取得
		for (size_t i = 0; i < tempTileSets.size(); ++i)
		{
			tempTileSets[i].tileWidth  = mapData["tilesets"][i]["tilewidth"];
			tempTileSets[i].tileHeight = mapData["tilesets"][i]["tileheight"];
			tempTileSets[i].tileNum    = mapData["tilesets"][i]["tilecount"];
			tempTileSets[i].columns    = mapData["tilesets"][i]["columns"];
			tempTileSets[i].firstGid   = mapData["tilesets"][i]["firstgid"];
			tempTileSets[i].imagePath  = mapData["tilesets"][i]["image"];
			// JSONファイルの親フォルダと画像の相対パスを結合
			tempTileSets[i].imagePath = parentPath + tempTileSets[i].imagePath;
		}

		// 各レイヤーの情報を取得
		for (size_t i = 0; i < mapData["layers"].size(); ++i)
		{
			// tilelayerの情報だけ読み込む
			if (mapData["layers"][i]["type"] == "tilelayer")
			{
				Layers temp;
				temp.height  = mapData["layers"][i]["height"];
				temp.width   = mapData["layers"][i]["width"];
				temp.name	 = mapData["layers"][i]["name"];
				temp.opacity = mapData["layers"][i]["opacity"];
				temp.visible = mapData["layers"][i]["visible"];
				temp.data	 = mapData["layers"][i]["data"].get<vector<int>>();
				tempLayers.push_back(temp);
			}
			// objectlayerの情報だけ読み込む
			else if (mapData["layers"][i]["type"] == "objectgroup")
			{
				ObjLayers temp;
				temp.name = mapData["layers"][i]["name"];
				// オブジェクト情報の読み込み
				for (size_t j = 0; j < mapData["layers"][i]["objects"].size(); ++j)
				{
					Object temp2;
					temp2.name	 = mapData["layers"][i]["objects"][j]["name"];
					temp2.type	 = mapData["layers"][i]["objects"][j]["type"];
					temp2.posX	 = mapData["layers"][i]["objects"][j]["x"];
					temp2.posY	 = mapData["layers"][i]["objects"][j]["y"];
					temp2.width	 = mapData["layers"][i]["objects"][j]["width"];
					temp2.height = mapData["layers"][i]["objects"][j]["height"];
					if (mapData["layers"][i]["objects"][j].contains("properties"))
					{
						for (size_t k = 0; k < mapData["layers"][i]["objects"][j]["properties"].size(); ++k)
						{
							Property temp3;
							temp3.name  = mapData["layers"][i]["objects"][j]["properties"][k]["name"];
							temp3.type  = mapData["layers"][i]["objects"][j]["properties"][k]["type"];
							temp3.value = mapData["layers"][i]["objects"][j]["properties"][k]["value"];
							temp2.properties.push_back(temp3);
						}
					}
					temp.objects.push_back(temp2);
				}
				tempObjLayers.push_back(temp);
			}
		}
	}
	catch (const json::exception& e)
	{
		// データの取得に失敗したら終了
		return;
	}

	// 古い画像データを解放
	sprRelease();

	// 一時変数からメンバ変数への反映処理
	mapWidth   = tempMapWidth;
	mapHeight  = tempMapHeight;
	tileWidth  = tempTileWidth;
	tileHeight = tempTileHeight;
	tileSets   = move(tempTileSets);
	layers	   = move(tempLayers);
	objLayers  = move(tempObjLayers);

	// 明示的にファイルを閉じる
	mapFile.close();
}

// タイルセットの添字を取得する関数
int Map::GetTilesetIndex(int gid) const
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
VECTOR2 Map::CalculationTexPos(int gid) const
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
	texPos.x = static_cast<float>((localid % tileSets[i].columns) * tileSets[i].tileWidth);
	texPos.y = static_cast<float>((localid / tileSets[i].columns) * tileSets[i].tileHeight);
	
	return texPos;
}

// 描画位置を求める関数
VECTOR2 Map::CalculationPos(int index) const
{
	if (mapWidth == 0)
	{
		return { 0.0f,0.0f };
	}

	VECTOR2 pos;
	pos.x = static_cast<float>((index % mapWidth) * tileWidth);
	pos.y = static_cast<float>((index / mapWidth) * tileHeight);

	return pos;
}

// タイルの矩形を作成する関数
HIT_RECT Map::CreateTileRect(int index) const
{
	// 矩形作成に必要な情報の取得
	VECTOR2 pos		= CalculationPos(index);
	VECTOR2 hitSize = { static_cast<float>(tileWidth),static_cast<float>(tileHeight) };
	pos.x += hitSize.x * 0.5f;
	pos.y += hitSize.y * 0.5f;

	// 矩形を作成
	HIT_RECT rect;
	rect = Collision::createHIT_RECT(pos, hitSize);

	// 作成した矩形を返す
	return rect;
}

// Collisionレイヤーの配列番号を取得する関数
int Map::GetCollisionLayerIndex() const
{
	// layersのnameがCollisionと一致するか走査
	for (size_t i = 0; i < layers.size(); ++i)
	{
		if (layers[i].name == "Collision")
		{
			// 一致すれば、その配列番号を返す
			return static_cast<int>(i);
		}
	}
	// そうでなければ、-1を返す
	return - 1;
}

// 矩形がマップ上のどのマスに重なっているかを求める関数
Map::TileRange Map::GetTileRange(const HIT_RECT& rect) const
{
	TileRange tr;
	tr.left   = static_cast<int>(floor(rect.LEFT_END  / tileWidth));
	tr.right  = static_cast<int>(floor(rect.RIGHT_END / tileWidth));
	tr.top 	  = static_cast<int>(floor(rect.UP_END	  / tileHeight));
	tr.bottom = static_cast<int>(floor(rect.DOWN_END  / tileHeight));

	if (tr.left < 0) tr.left = 0;
	if (tr.right >= mapWidth) tr.right = mapWidth - 1;
	if (tr.top < 0) tr.top = 0;
	if (tr.bottom >= mapHeight) tr.bottom = mapHeight - 1;

	return tr;
}

// 指定したレイヤーの配列番号を取得
int Map::GetObjectLayerIndex(const std::string& name) const
{
	// 全オブジェクトレイヤーを探索
	for (size_t i = 0; i < objLayers.size(); ++i)
	{
		// 指定されたレイヤー名と比較
		if (objLayers[i].name == name)
		{
			// 一致すれば、その配列番号を返す
			return static_cast<int>(i);
		}
	}
	// そうでなければ、-1を返す
	return -1;
}
