#pragma once
#include "raylib.h"

struct InventoryItem {
    int id;
    const char* name;
    int price;
    Color color;
    int gridWidth;
    int gridHeight;
    int shape[4][4];
};

struct DraggableItem {
    InventoryItem baseItem;
    Vector2 homePos;
    Vector2 currentPos;
    bool isPlaced;
    float rotationAngle;
};

void RotateItem(DraggableItem& item);
