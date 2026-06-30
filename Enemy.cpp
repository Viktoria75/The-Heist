#include "Enemy.h"
#include "rlgl.h"
#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

static float Vec2Len(Vector2 v){return sqrtf(v.x*v.x+v.y*v.y);}
static Vector2 Vec2Norm(Vector2 v){float l=Vec2Len(v);if(l<0.0001f)return{1,0};return{v.x/l,v.y/l};}
static float Vec2Dot(Vector2 a,Vector2 b){return a.x*b.x+a.y*b.y;}

void InitEnemy(Enemy& e, std::vector<Vector2> wps, float speed, float fov, float range) {
    e.waypoints=wps; e.currentWP=0; e.pos=wps[0]; e.speed=speed;
    e.facing={1,0}; e.fovDeg=fov; e.viewRange=range;
}

static bool EnemyCollides(Vector2 pos, float half) {
    int x0=(int)(pos.x-half)/TILE_SZ, y0=(int)(pos.y-half)/TILE_SZ;
    int x1=(int)(pos.x+half)/TILE_SZ, y1=(int)(pos.y+half)/TILE_SZ;
    for(int ty=y0;ty<=y1;ty++) for(int tx=x0;tx<=x1;tx++) if(!IsTileWalkable(tx,ty)) return true;
    return false;
}

void UpdateEnemy(Enemy& e, float dt) {
    if(e.waypoints.empty()) return;
    const float HALF=12.0f;
    Vector2 target=e.waypoints[e.currentWP];
    Vector2 diff={target.x-e.pos.x, target.y-e.pos.y};
    float dist=Vec2Len(diff);
    if(dist<4.0f){e.currentWP=(e.currentWP+1)%(int)e.waypoints.size();return;}
    Vector2 dir=Vec2Norm(diff);
    e.facing=dir;
    Vector2 np=e.pos; np.x+=dir.x*e.speed*dt;
    if(!EnemyCollides(np,HALF)) e.pos.x=np.x;
    np=e.pos; np.y+=dir.y*e.speed*dt;
    if(!EnemyCollides(np,HALF)) e.pos.y=np.y;
}

static float CastRay(Vector2 o, Vector2 d, float maxD, bool crouch) {
    for(float t=0;t<maxD;t+=4.0f){
        int tx=(int)(o.x+d.x*t)/TILE_SZ, ty=(int)(o.y+d.y*t)/TILE_SZ;
        if(IsTileBlocking(tx,ty)) return t;
        if(crouch&&IsTileShortCover(tx,ty)) return t;
    }
    return maxD;
}

static float CastRayVis(Vector2 o, Vector2 d, float maxD) {
    for(float t=0;t<maxD;t+=4.0f){
        int tx=(int)(o.x+d.x*t)/TILE_SZ, ty=(int)(o.y+d.y*t)/TILE_SZ;
        if(IsTileBlocking(tx,ty)) return t;
    }
    return maxD;
}

bool EnemyCanSeePlayer(const Enemy& e, Vector2 pPos, bool crouch) {
    Vector2 toP={pPos.x-e.pos.x, pPos.y-e.pos.y};
    float dist=Vec2Len(toP);
    if(dist>e.viewRange) return false;
    Vector2 dir=Vec2Norm(toP);
    float halfFOV=(e.fovDeg/2.0f)*PI/180.0f;
    if(Vec2Dot(e.facing,dir)<cosf(halfFOV)) return false;
    return CastRay(e.pos,dir,dist,crouch)>=dist-8.0f;
}

void DrawEnemy3D(const Enemy& e) {
    float px=e.pos.x/TILE_SZ, pz=e.pos.y/TILE_SZ;
    DrawCylinder({px,0,pz}, 0.3f, 0.3f, 1.2f, 12, (Color){220,60,60,255});
    DrawCylinderWires({px,0,pz}, 0.3f, 0.3f, 1.2f, 12, (Color){150,30,30,255});
    DrawSphere({px,1.35f,pz}, 0.22f, (Color){220,60,60,255});
    //facing indicator
    DrawCylinder({px+e.facing.x*0.4f, 1.2f, pz+e.facing.y*0.4f}, 0.06f,0.0f,0.2f, 6, (Color){255,100,100,255});
}

void DrawVisionCone3D(const Enemy& e) {
    int numRays=30;
    float halfFOV=(e.fovDeg/2.0f)*PI/180.0f;
    float baseAng=atan2f(e.facing.y, e.facing.x);
    float ex=e.pos.x/TILE_SZ, ez=e.pos.y/TILE_SZ;
    Vector3 origin={ex, 0.02f, ez};
    Vector3 prev=origin;
    bool first=true;

    rlDisableBackfaceCulling();
    for(int i=0;i<=numRays;i++){
        float t=(float)i/(float)numRays;
        float ang=baseAng-halfFOV+t*2.0f*halfFOV;
        Vector2 dir={cosf(ang),sinf(ang)};
        float d=CastRayVis(e.pos,dir,e.viewRange);
        float endX=(e.pos.x+dir.x*d)/TILE_SZ;
        float endZ=(e.pos.y+dir.y*d)/TILE_SZ;
        Vector3 endPt={endX, 0.02f, endZ};
        if(!first) DrawTriangle3D(origin, endPt, prev, (Color){255,50,50,30});
        prev=endPt;
        first=false;
    }
    rlEnableBackfaceCulling();
}
