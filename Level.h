#pragma once
#include "raylib.h"

const int TILE_FLOOR = 0;
const int TILE_WALL = 1;
const int TILE_TALL_COVER = 2;
const int TILE_SHORT_COVER = 3;
const int TILE_CHEST = 4;
const int TILE_EXIT = 5;

const int MAX_LW = 26;
const int MAX_LH = 20;
const int TILE_SZ = 48; //used for game logic (pixel coords)

extern int levelMap[MAX_LH][MAX_LW];
extern int curLW, curLH;

void LoadLevel(int levelNum);
void DrawLevel3D();
bool IsTileWalkable(int tx, int ty);
bool IsTileBlocking(int tx, int ty);
bool IsTileShortCover(int tx, int ty);
int  GetTile(int tx, int ty);
Vector2 GetTileWorldCenter(int tx, int ty);
Vector2 GetStartWorldPos();
Vector2 GetExitWorldPos();

//returns positions of all chests in current level
int GetChestPositions(Vector2* outPositions, int maxCount);
