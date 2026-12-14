//----< インクルード >-----------------------------------------------------------
#include "Map.h"
#include <fstream>

using namespace GameLib;
using namespace input;
using namespace std;
using json = nlohmann::json;

Map::Map()
{
	LoadTest();
}

void Map::Render()
{

}

void Map::LoadTest()
{
	ifstream MapTestFile("Data/Maps/TestMap.json");

	json TestData;
	
	if (MapTestFile.is_open())
	{
		MapTestFile >> TestData;
	
		TestWidth  = TestData["width"];
		TestHeight = TestData["height"];
	}
	MapTestFile.close();
}