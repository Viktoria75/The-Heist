#pragma once
#include "raylib.h"
#include "Level.h"
#include <vector>

struct Enemy {
    Vector2 pos;
    float speed;
    std::vector<Vector2> waypoints;
    int currentWP;
    Vector2 facing;
    float fovDeg;
    float viewRange;
};

void  InitEnemy(Enemy& e, std::vector<Vector2> wps, float speed, float fov, float range);
void  UpdateEnemy(Enemy& e, float dt);
bool  EnemyCanSeePlayer(const Enemy& e, Vector2 playerPos, bool playerCrouching);
void  DrawEnemy3D(const Enemy& e);
void  DrawVisionCone3D(const Enemy& e);
