#include "Item.h"

void RotateItem(DraggableItem& item) {
    int temp[4][4] = {0};
    for (int r = 0; r < item.baseItem.gridHeight; r++) {
        for (int c = 0; c < item.baseItem.gridWidth; c++) {
            temp[c][item.baseItem.gridHeight - 1 - r] = item.baseItem.shape[r][c];
        }
    }
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) item.baseItem.shape[r][c] = temp[r][c];
    }
    int tempW = item.baseItem.gridWidth;
    item.baseItem.gridWidth = item.baseItem.gridHeight;
    item.baseItem.gridHeight = tempW;

    item.rotationAngle += 90.0f;
    if (item.rotationAngle >= 360.0f) item.rotationAngle = 0.0f;
}
