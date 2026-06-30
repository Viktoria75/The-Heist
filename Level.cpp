#include "Level.h"
#include "rlgl.h"
#include <cstring>

int levelMap[MAX_LH][MAX_LW];
int curLW = 20, curLH = 15;

//level data
//level 1: 14x10, easy
static const int L1_W=14, L1_H=10;
static const int map1[10][14] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,2,0,0,0,0,3,0,0,0,0,1},
    {1,0,0,0,0,0,1,0,0,0,0,2,0,1},
    {1,0,1,1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,3,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,3,0,0,0,0,2,0,0,0,0,4,1},
    {1,5,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

//level 2: 20x15, medium
static const int L2_W=20, L2_H=15;
static const int map2[15][20] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,1,0,2,0,0,0,0,0,0,0,0,0,2,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1},
    {1,0,0,0,0,0,3,0,0,0,0,0,0,3,0,0,1,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,0,1,1,1,0,0,0,2,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,1},
    {1,0,0,0,1,1,0,3,0,0,0,0,0,0,0,0,3,0,0,1},
    {1,0,0,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1},
    {1,0,3,0,0,0,0,2,0,0,0,0,0,0,0,4,2,0,4,1},
    {1,5,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

//level 3: 26x18, hard
static const int L3_W=26, L3_H=18;
static const int map3[18][26] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1},
    {1,0,0,0,1,0,2,0,0,0,0,0,3,0,0,2,0,0,0,1,0,0,2,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,0,0,0,0,1,1,0,0,0,0,0,1,1,1,0,0,0,0,0,1},
    {1,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1},
    {1,1,1,0,1,1,1,0,0,0,2,0,0,0,0,0,0,0,0,1,0,0,0,2,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,4,0,0,1},
    {1,0,0,0,1,1,0,3,0,0,0,1,0,0,0,0,3,0,0,1,1,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,1},
    {1,0,3,0,0,0,0,2,0,0,0,0,0,0,0,1,1,0,0,1,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,2,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,4,1},
    {1,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

void LoadLevel(int levelNum) {
    memset(levelMap, 0, sizeof(levelMap));
    if (levelNum == 0) {
        curLW = L1_W; curLH = L1_H;
        for (int y=0;y<L1_H;y++) for(int x=0;x<L1_W;x++) levelMap[y][x]=map1[y][x];
    } else if (levelNum == 1) {
        curLW = L2_W; curLH = L2_H;
        for (int y=0;y<L2_H;y++) for(int x=0;x<L2_W;x++) levelMap[y][x]=map2[y][x];
    } else {
        curLW = L3_W; curLH = L3_H;
        for (int y=0;y<L3_H;y++) for(int x=0;x<L3_W;x++) levelMap[y][x]=map3[y][x];
    }
}

int GetTile(int tx, int ty) {
    if (tx<0||tx>=curLW||ty<0||ty>=curLH) return TILE_WALL;
    return levelMap[ty][tx];
}
bool IsTileWalkable(int tx, int ty) { int t=GetTile(tx,ty); return t==TILE_FLOOR||t==TILE_CHEST||t==TILE_EXIT; }
bool IsTileBlocking(int tx, int ty) { int t=GetTile(tx,ty); return t==TILE_WALL||t==TILE_TALL_COVER; }
bool IsTileShortCover(int tx, int ty) { return GetTile(tx,ty)==TILE_SHORT_COVER; }

Vector2 GetTileWorldCenter(int tx, int ty) {
    return {tx*(float)TILE_SZ+TILE_SZ/2.0f, ty*(float)TILE_SZ+TILE_SZ/2.0f};
}
Vector2 GetStartWorldPos() {
    for(int y=0;y<curLH;y++) for(int x=0;x<curLW;x++) if(levelMap[y][x]==TILE_EXIT) return GetTileWorldCenter(x,y);
    return {TILE_SZ*1.5f, TILE_SZ*(curLH-2.0f)+TILE_SZ/2.0f};
}
Vector2 GetExitWorldPos() { return GetStartWorldPos(); }

int GetChestPositions(Vector2* out, int maxCount) {
    int n=0;
    for(int y=0;y<curLH&&n<maxCount;y++)
        for(int x=0;x<curLW&&n<maxCount;x++)
            if(levelMap[y][x]==TILE_CHEST) out[n++]=GetTileWorldCenter(x,y);
    return n;
}

//3d rendering
static const float T = 1.0f; //tile size in 3d units
static const float WALL_H = 2.5f;
static const float TALL_H = 1.8f;
static const float SHORT_H = 0.7f;

//convert pixel coords to 3d world
static Vector3 To3D(float px, float py, float h) {
    return {px/TILE_SZ, h, py/TILE_SZ};
}

void DrawLevel3D() {
    for(int y=0;y<curLH;y++) {
        for(int x=0;x<curLW;x++) {
            float cx = x + 0.5f;
            float cz = y + 0.5f;
            int tile = levelMap[y][x];

            //floor for all tiles
            DrawPlane({cx, 0, cz}, {T, T}, (Color){45,45,55,255});

            switch(tile) {
                case TILE_WALL:
                    DrawCubeV({cx, WALL_H/2, cz}, {T, WALL_H, T}, (Color){80,65,50,255});
                    DrawCubeWiresV({cx, WALL_H/2, cz}, {T, WALL_H, T}, (Color){50,40,30,255});
                    break;
                case TILE_TALL_COVER:
                    DrawCubeV({cx, TALL_H/2, cz}, {T*0.85f, TALL_H, T*0.85f}, (Color){110,80,50,255});
                    DrawCubeWiresV({cx, TALL_H/2, cz}, {T*0.85f, TALL_H, T*0.85f}, (Color){70,50,30,255});
                    break;
                case TILE_SHORT_COVER:
                    DrawCubeV({cx, SHORT_H/2, cz}, {T*0.7f, SHORT_H, T*0.7f}, (Color){90,100,60,255});
                    DrawCubeWiresV({cx, SHORT_H/2, cz}, {T*0.7f, SHORT_H, T*0.7f}, (Color){60,70,40,255});
                    break;
                case TILE_CHEST: {
                    DrawCubeV({cx, 0.35f, cz}, {T*0.6f, 0.7f, T*0.6f}, (Color){200,170,50,255});
                    DrawCubeWiresV({cx, 0.35f, cz}, {T*0.6f, 0.7f, T*0.6f}, (Color){150,120,30,255});
                    break;
                }
                case TILE_EXIT:
                    DrawPlane({cx, 0.01f, cz}, {T, T}, (Color){30,80,30,255});
                    break;
            }
        }
    }
}
