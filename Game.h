#pragma once
#include "raylib.h"
#include <vector>
#include "Item.h"
#include "Player.h"
#include "Enemy.h"
#include "Level.h"

enum GameState {
    STATE_MENU, STATE_INTRO, STATE_TUTORIAL, STATE_STEALTH,
    STATE_INVENTORY, STATE_WIN, STATE_LEVEL_CLEAR, STATE_GAME_OVER
};

struct ChestInfo {
    Vector2 pos;
    bool opened;
};

class Game {
public:
    Game();
    ~Game();
    void Run();
private:
    void Init();
    void UpdateMenu();      void DrawMenu();
    void UpdateIntro();     void DrawIntro();
    void UpdateTutorial();  void DrawTutorial();
    void UpdateStealth();   void DrawStealth();
    void UpdateInventory(); void DrawInventory();
    void UpdateLevelClear();void DrawLevelClear();
    void UpdateWin();       void DrawWin();
    void UpdateGameOver();  void DrawGameOver();

    void SetupLevel();
    void SetupLootForChest(int chestIdx);
    void ResetIntro();

    GameState state;
    int levelNum; //0,1,2
    int quota;    //money needed to pass

    //intro
    const char* introLines[6];
    int introLineCount, currentLine, currentChar;
    float charTimer, charDelay;
    bool introSkipReady;

    //stealth
    Player player;
    std::vector<Enemy> enemies;
    Camera3D cam3d;
    std::vector<ChestInfo> chests;
    bool allChestsLooted;
    int activeChest; //which chest we're looting

    //inventory
    static const int INV_ROWS=5, INV_COLS=5;
    int invGrid[INV_ROWS][INV_COLS];
    std::vector<DraggableItem> currentLoot; //items from current chest
    std::vector<DraggableItem> bagItems;    //items already in bag
    int heldIndex, cellSize, spacing;

    //score
    int totalMoney; //accumulated across chests in a level
    int nextItemId;
};
