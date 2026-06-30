#include "Player.h"
#include "Level.h"
#include <math.h>

void InitPlayer(Player& p, Vector2 startPos) {
    p.pos = startPos;
    p.size = 12.0f;
    p.speed = 150.0f;
    p.crouchSpeed = 70.0f;
    p.isCrouching = false;
}

static bool CollidesWithLevel(Rectangle rect) {
    int x0=(int)(rect.x)/TILE_SZ, y0=(int)(rect.y)/TILE_SZ;
    int x1=(int)(rect.x+rect.width)/TILE_SZ, y1=(int)(rect.y+rect.height)/TILE_SZ;
    for(int ty=y0;ty<=y1;ty++) for(int tx=x0;tx<=x1;tx++) if(!IsTileWalkable(tx,ty)) return true;
    return false;
}

void UpdatePlayer(Player& p, float dt) {
    p.isCrouching = IsKeyDown(KEY_LEFT_SHIFT)||IsKeyDown(KEY_RIGHT_SHIFT);
    float spd = p.isCrouching ? p.crouchSpeed : p.speed;
    float dx=0, dy=0;
    if(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP)) dy-=1;
    if(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN)) dy+=1;
    if(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT)) dx-=1;
    if(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT)) dx+=1;
    if(dx!=0&&dy!=0){float inv=1.0f/sqrtf(2.0f);dx*=inv;dy*=inv;}

    Vector2 np=p.pos;
    np.x+=dx*spd*dt;
    Rectangle tr={np.x-p.size,p.pos.y-p.size,p.size*2,p.size*2};
    if(!CollidesWithLevel(tr)) p.pos.x=np.x;

    np=p.pos;
    np.y+=dy*spd*dt;
    tr={p.pos.x-p.size,np.y-p.size,p.size*2,p.size*2};
    if(!CollidesWithLevel(tr)) p.pos.y=np.y;
}

void DrawPlayer3D(const Player& p) {
    float px = p.pos.x/TILE_SZ, pz = p.pos.y/TILE_SZ;
    float h = p.isCrouching ? 0.4f : 0.8f;
    float r = p.isCrouching ? 0.2f : 0.28f;
    Color body = p.isCrouching ? (Color){50,150,200,255} : (Color){70,180,230,255};
    DrawCylinder({px,0,pz}, r, r, h, 12, body);
    DrawCylinderWires({px,0,pz}, r, r, h, 12, (Color){30,100,160,255});
    //head
    DrawSphere({px, h+0.15f, pz}, 0.18f, body);
}

Rectangle GetPlayerBounds(const Player& p) {
    return {p.pos.x-p.size, p.pos.y-p.size, p.size*2, p.size*2};
}
