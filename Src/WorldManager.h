#pragma once

#include <vector>

using namespace std;

struct Cell
{
	int32_t x;
	int32_t y;
};
using WorldGrid = vector<Cell>;

class WorldManager
{
private:
	WorldGrid _worldGrid;

public:
	static WorldManager& GetInstance() 
	{
		static WorldManager _instance;
		return _instance;
	}

	void Init();
	void Update();
};

