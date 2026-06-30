#pragma once
#include "raylib.h"

struct Player {
    Vector2 pos;
    float size;
    float speed;
    float crouchSpeed;
    bool isCrouching;
};

void InitPlayer(Player& p, Vector2 startPos);
void UpdatePlayer(Player& p, float dt);
void DrawPlayer3D(const Player& p);
Rectangle GetPlayerBounds(const Player& p);
