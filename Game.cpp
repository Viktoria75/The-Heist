#include "Game.h"
#include <cstring>
#include <cmath>
#include <cstdio>

Game::Game() : state(STATE_MENU), levelNum(0), quota(0), heldIndex(-1), cellSize(45), spacing(5),
               totalMoney(0), nextItemId(1), activeChest(-1),
               currentLine(0), currentChar(0), charTimer(0), charDelay(0.04f),
               introSkipReady(false), introLineCount(5) {
    introLines[0] = "You are a thief. Not by choice, but by necessity.";
    introLines[1] = "Your family is starving, and the landlord wants his dues.";
    introLines[2] = "Tonight, you break into the merchant's vault.";
    introLines[3] = "Your bag can only carry so much... choose wisely.";
    introLines[4] = "Sneak past the guard. Grab what you can. Get out alive.";
    memset(invGrid, 0, sizeof(invGrid));

    cam3d.position = { 0.0f, 15.0f, 10.0f };
    cam3d.target = { 0.0f, 0.0f, 0.0f };
    cam3d.up = { 0.0f, 1.0f, 0.0f };
    cam3d.fovy = 45.0f;
    cam3d.projection = CAMERA_PERSPECTIVE;
}

Game::~Game() { CloseWindow(); }

void Game::ResetIntro() {
    currentLine = 0; currentChar = 0; charTimer = 0; introSkipReady = false;
}

void Game::SetupLevel() {
    LoadLevel(levelNum);
    InitPlayer(player, GetStartWorldPos());

    //clear previous state
    enemies.clear();
    chests.clear();
    bagItems.clear();
    currentLoot.clear();
    memset(invGrid, 0, sizeof(invGrid));
    heldIndex = -1;
    totalMoney = 0;
    activeChest = -1;
    allChestsLooted = false;
    nextItemId = 1;

    //set quota and enemies based on level
    if (levelNum == 0) {
        quota = 50;
        std::vector<Vector2> wps = {
            GetTileWorldCenter(5,  1), GetTileWorldCenter(12, 1),
            GetTileWorldCenter(12, 6), GetTileWorldCenter(8,  6),
            GetTileWorldCenter(8,  1), GetTileWorldCenter(5,  1)
        };
        Enemy e; InitEnemy(e, wps, 60.0f, 90.0f, 220.0f);
        enemies.push_back(e);
    } else if (levelNum == 1) {
        quota = 100;
        std::vector<Vector2> wps1 = {
            GetTileWorldCenter(5,  1), GetTileWorldCenter(12, 1),
            GetTileWorldCenter(12, 6), GetTileWorldCenter(17, 6),
            GetTileWorldCenter(17, 12), GetTileWorldCenter(8,  12),
            GetTileWorldCenter(8,  8), GetTileWorldCenter(3,  8),
            GetTileWorldCenter(3,  6), GetTileWorldCenter(5,  3)
        };
        Enemy e1; InitEnemy(e1, wps1, 80.0f, 90.0f, 220.0f);
        enemies.push_back(e1);
        
        std::vector<Vector2> wps2 = {
            GetTileWorldCenter(15, 12), GetTileWorldCenter(15, 8),
            GetTileWorldCenter(19, 8), GetTileWorldCenter(19, 12)
        };
        Enemy e2; InitEnemy(e2, wps2, 70.0f, 90.0f, 220.0f);
        enemies.push_back(e2);
    } else {
        quota = 200;
        std::vector<Vector2> wps1 = {
            GetTileWorldCenter(5,  1), GetTileWorldCenter(15, 1),
            GetTileWorldCenter(15, 6), GetTileWorldCenter(5, 6)
        };
        Enemy e1; InitEnemy(e1, wps1, 90.0f, 100.0f, 250.0f);
        enemies.push_back(e1);

        std::vector<Vector2> wps2 = {
            GetTileWorldCenter(22, 2), GetTileWorldCenter(22, 12),
            GetTileWorldCenter(17, 12), GetTileWorldCenter(17, 2)
        };
        Enemy e2; InitEnemy(e2, wps2, 100.0f, 100.0f, 250.0f);
        enemies.push_back(e2);
        
        std::vector<Vector2> wps3 = {
            GetTileWorldCenter(3, 15), GetTileWorldCenter(12, 15),
            GetTileWorldCenter(12, 10), GetTileWorldCenter(3, 10)
        };
        Enemy e3; InitEnemy(e3, wps3, 80.0f, 100.0f, 250.0f);
        enemies.push_back(e3);
    }

    Vector2 cp[10];
    int count = GetChestPositions(cp, 10);
    for (int i = 0; i < count; i++) {
        chests.push_back({cp[i], false});
    }
}

void Game::SetupLootForChest(int chestIdx) {
    currentLoot.clear();
    heldIndex = -1;

    struct LootDef { const char* name; int price; Color col; int w; int h; int shape[4][4]; };
    LootDef defs[] = {
        {"Dagger",10,{180,180,200,255},1,3,{{1,0,0,0},{1,0,0,0},{1,0,0,0},{0,0,0,0}}},
        {"Gold Ring",25,{255,215,0,255},1,1,{{1,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}}},
        {"Gold Bar",20,{255,200,50,255},2,1,{{1,1,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}}},
        {"Crown",50,{255,230,80,255},3,2,{{1,1,1,0},{0,1,0,0},{0,0,0,0},{0,0,0,0}}},
        {"Goblet",15,{200,160,60,255},1,2,{{1,0,0,0},{1,0,0,0},{0,0,0,0},{0,0,0,0}}},
        {"Necklace",30,{220,100,220,255},3,1,{{1,1,1,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}}},
        {"Gem",35,{100,220,255,255},1,1,{{1,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}}},
        {"Sword",15,{170,170,190,255},1,4,{{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0}}},
    };

    //generate random loot for this chest based on level
    int numItems = GetRandomValue(3 + levelNum, 6 + levelNum*2);
    
    //sometimes chests can be empty-ish on higher levels
    if (levelNum > 0 && GetRandomValue(0, 100) < 20) {
        numItems = GetRandomValue(1, 2);
    }

    float panelX = 560.0f;
    float yOff = 80.0f;
    for (int i = 0; i < numItems; i++) {
        int dIdx = GetRandomValue(0, 7);
        InventoryItem item = {nextItemId++, defs[dIdx].name, defs[dIdx].price, defs[dIdx].col, defs[dIdx].w, defs[dIdx].h, {}};
        memcpy(item.shape, defs[dIdx].shape, sizeof(item.shape));
        Vector2 home = {panelX + (i % 3) * 120.0f, yOff + (i / 3) * 110.0f};
        currentLoot.push_back({item, home, home, false, 0.0f});
    }
}

void Game::Init() {
    InitWindow(1024, 768, "The Heist");
    SetTargetFPS(60);
}

//menu
void Game::UpdateMenu() {
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        levelNum = 0;
        SetupLevel();
        ResetIntro();
        state = STATE_INTRO;
    }
}
void Game::DrawMenu() {
    ClearBackground({15, 15, 25, 255});
    const char* title = "THE HEIST";
    int tw = MeasureText(title, 60);
    DrawText(title, 512 - tw/2, 250, 60, (Color){255, 215, 0, 255});
    const char* sub = "[ Press ENTER to Start ]";
    int sw = MeasureText(sub, 24);
    float alpha = (sinf(GetTime() * 3.0f) + 1.0f) / 2.0f;
    DrawText(sub, 512 - sw/2, 380, 24, ColorAlpha(WHITE, 0.4f + alpha * 0.6f));
}

//intro
void Game::UpdateIntro() {
    charTimer += GetFrameTime();
    if (charTimer >= charDelay) {
        charTimer = 0;
        if (currentLine < introLineCount) {
            currentChar++;
            if (currentChar > (int)strlen(introLines[currentLine])) {
                currentChar = 0;
                currentLine++;
            }
        } else {
            introSkipReady = true;
        }
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        if (introSkipReady) { state = STATE_TUTORIAL; }
        else { currentLine = introLineCount; introSkipReady = true; }
    }
}
void Game::DrawIntro() {
    ClearBackground({10, 10, 18, 255});
    float y = 200;
    for (int i = 0; i < introLineCount; i++) {
        if (i < currentLine) {
            DrawText(introLines[i], 100, y, 22, (Color){200, 200, 200, 255});
        } else if (i == currentLine) {
            char buf[256] = {0};
            int len = currentChar < (int)strlen(introLines[i]) ? currentChar : (int)strlen(introLines[i]);
            strncpy(buf, introLines[i], len);
            DrawText(buf, 100, y, 22, WHITE);
        }
        y += 40;
    }
    if (introSkipReady) {
        const char* prompt = "[ Press ENTER to continue ]";
        float a = (sinf(GetTime()*3.0f)+1.0f)/2.0f;
        DrawText(prompt, 100, y + 40, 20, ColorAlpha((Color){255,215,0,255}, 0.5f+a*0.5f));
    }
}

//tutorial
void Game::UpdateTutorial() {
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        state = STATE_STEALTH;
    }
}

void Game::DrawTutorial() {
    ClearBackground({15, 18, 25, 255});
    DrawText("HOW TO PLAY", 512 - MeasureText("HOW TO PLAY", 40)/2, 30, 40, (Color){255,215,0,255});
    //simplified tutorial drawing
    DrawText("WASD: Move, SHIFT: Crouch, E: Interact", 100, 150, 20, WHITE);
    DrawText("Walls and Tall Cover (brown boxes) hide you completely.", 100, 200, 20, LIGHTGRAY);
    DrawText("Low Cover (green bushes) only hides you if you CROUCH.", 100, 250, 20, LIGHTGRAY);
    DrawText("Loot chests to get items and fit them in your bag.", 100, 300, 20, LIGHTGRAY);
    DrawText(TextFormat("You must meet the quota of $%d for this level.", quota), 100, 350, 20, (Color){255,215,0,255});
    DrawText("Escape via the green EXIT tile once you have enough.", 100, 400, 20, LIGHTGRAY);
    
    const char* prompt = "[ Press ENTER to begin the heist ]";
    float a = (sinf(GetTime()*3.0f)+1.0f)/2.0f;
    int pw = MeasureText(prompt, 22);
    DrawText(prompt, 512 - pw/2, 600, 22, ColorAlpha((Color){255,215,0,255}, 0.5f+a*0.5f));
}

//stealth
void Game::UpdateStealth() {
    float dt = GetFrameTime();
    UpdatePlayer(player, dt);
    for (auto& e : enemies) UpdateEnemy(e, dt);

    cam3d.position = { player.pos.x / TILE_SZ, 12.0f, player.pos.y / TILE_SZ + 8.0f };
    cam3d.target = { player.pos.x / TILE_SZ, 0.0f, player.pos.y / TILE_SZ };

    activeChest = -1;
    for (int i = 0; i < chests.size(); i++) {
        if (chests[i].opened) continue;
        float dx = player.pos.x - chests[i].pos.x;
        float dy = player.pos.y - chests[i].pos.y;
        if (sqrtf(dx*dx + dy*dy) < TILE_SZ * 1.2f) {
            activeChest = i;
            break;
        }
    }

    if (activeChest != -1 && IsKeyPressed(KEY_E)) {
        chests[activeChest].opened = true;
        SetupLootForChest(activeChest);
        state = STATE_INVENTORY;
        
        bool allOpened = true;
        for (const auto& c : chests) if (!c.opened) allOpened = false;
        allChestsLooted = allOpened;
        return;
    }

    //check exit
    Vector2 exitPos = GetExitWorldPos();
    float ex = player.pos.x - exitPos.x;
    float ey = player.pos.y - exitPos.y;
    if (sqrtf(ex*ex + ey*ey) < TILE_SZ * 1.0f) {
        if (totalMoney >= quota) {
            if (levelNum < 2) {
                state = STATE_LEVEL_CLEAR;
            } else {
                state = STATE_WIN;
            }
        } else {
            //not enough money, maybe warn player
        }
        return;
    }

    for (const auto& e : enemies) {
        if (EnemyCanSeePlayer(e, player.pos, player.isCrouching)) {
            state = STATE_GAME_OVER;
            return;
        }
    }
}

void Game::DrawStealth() {
    ClearBackground({20, 20, 30, 255});
    BeginMode3D(cam3d);
        DrawLevel3D();
        for (const auto& e : enemies) {
            DrawVisionCone3D(e);
            DrawEnemy3D(e);
        }
        DrawPlayer3D(player);
    EndMode3D();

    DrawText("WASD: Move   |   SHIFT: Crouch   |   E: Interact", 10, 10, 16, GRAY);
    DrawText(TextFormat("Level %d  |  Quota: $%d  |  Money: $%d", levelNum + 1, quota, totalMoney), 10, 30, 20, (Color){255,215,0,255});
    
    if (player.isCrouching) DrawText("[CROUCHING]", 10, 55, 18, (Color){50,180,255,255});
    
    if (activeChest != -1) {
        const char* msg = "Press E to open chest";
        int mw = MeasureText(msg, 24);
        DrawText(msg, 512 - mw/2, 700, 24, (Color){255,215,0,255});
    }
    
    if (totalMoney < quota) {
        DrawText(TextFormat("Need $%d more to escape!", quota - totalMoney), 10, 80, 18, (Color){255,100,100,255});
    } else {
        DrawText("Quota met! Get back to the EXIT!", 10, 80, 18, (Color){100,255,100,255});
    }
}

//inventory
void Game::UpdateInventory() {
    Vector2 mp = GetMousePosition();

    if (heldIndex != -1) {
        DraggableItem& held = (heldIndex < bagItems.size()) ? bagItems[heldIndex] : currentLoot[heldIndex - bagItems.size()];
        
        float pw = held.baseItem.gridWidth * (cellSize + spacing);
        float ph = held.baseItem.gridHeight * (cellSize + spacing);
        held.currentPos = {mp.x - pw/2, mp.y - ph/2};

        if (IsKeyPressed(KEY_R)) RotateItem(held);

        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            int id = held.baseItem.id;
            for (int r=0;r<INV_ROWS;r++) for(int c=0;c<INV_COLS;c++) if(invGrid[r][c]==id) invGrid[r][c]=0;
            held.currentPos = held.homePos;
            held.isPlaced = false;
            
            //recalculate money
            totalMoney = 0;
            for (const auto& it : bagItems) if (it.isPlaced) totalMoney += it.baseItem.price;
            for (const auto& it : currentLoot) if (it.isPlaced) totalMoney += it.baseItem.price;
            
            heldIndex = -1;
        }
    }

    int gridStartX = 50, gridStartY = 150;
    int totalW = INV_COLS * (cellSize + spacing);
    int totalH = INV_ROWS * (cellSize + spacing);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (heldIndex == -1) {
            bool picked = false;
            if (mp.x >= gridStartX && mp.x <= gridStartX+totalW && mp.y >= gridStartY && mp.y <= gridStartY+totalH) {
                int cc = (mp.x-gridStartX)/(cellSize+spacing);
                int cr = (mp.y-gridStartY)/(cellSize+spacing);
                if (cc<INV_COLS && cr<INV_ROWS && invGrid[cr][cc]!=0) {
                    int cid = invGrid[cr][cc];
                    
                    for (int i=0; i<bagItems.size() && !picked; i++) {
                        if (bagItems[i].baseItem.id == cid) {
                            heldIndex = i; bagItems[i].isPlaced = false; picked = true;
                        }
                    }
                    for (int i=0; i<currentLoot.size() && !picked; i++) {
                        if (currentLoot[i].baseItem.id == cid) {
                            heldIndex = i + bagItems.size(); currentLoot[i].isPlaced = false; picked = true;
                        }
                    }
                    
                    if (picked) {
                        for(int r=0;r<INV_ROWS;r++) for(int c=0;c<INV_COLS;c++) if(invGrid[r][c]==cid) invGrid[r][c]=0;
                        totalMoney = 0;
                        for (const auto& it : bagItems) if (it.isPlaced) totalMoney += it.baseItem.price;
                        for (const auto& it : currentLoot) if (it.isPlaced) totalMoney += it.baseItem.price;
                    }
                }
            }
            if (!picked) {
                for (int i=0;i<(int)currentLoot.size();i++) {
                    if (!currentLoot[i].isPlaced) {
                        Rectangle ib = {currentLoot[i].currentPos.x, currentLoot[i].currentPos.y,
                            (float)(currentLoot[i].baseItem.gridWidth*(cellSize+spacing)),
                            (float)(currentLoot[i].baseItem.gridHeight*(cellSize+spacing))};
                        if (CheckCollisionPointRec(mp, ib)) { heldIndex = i + bagItems.size(); break; }
                    }
                }
            }
        } else {
            DraggableItem& hi = (heldIndex < bagItems.size()) ? bagItems[heldIndex] : currentLoot[heldIndex - bagItems.size()];
            float tx = hi.currentPos.x + cellSize/2.0f;
            float ty = hi.currentPos.y + cellSize/2.0f;
            int hc=-1, hr=-1;
            if (tx>=gridStartX && tx<=gridStartX+totalW && ty>=gridStartY && ty<=gridStartY+totalH) {
                hc = (tx-gridStartX)/(cellSize+spacing);
                hr = (ty-gridStartY)/(cellSize+spacing);
            }
            bool ok = (hc!=-1 && hr!=-1);
            if (ok) {
                for(int r=0;r<hi.baseItem.gridHeight && ok;r++)
                    for(int c=0;c<hi.baseItem.gridWidth && ok;c++)
                        if(hi.baseItem.shape[r][c]==1) {
                            int tr=hr+r, tc=hc+c;
                            if(tr>=INV_ROWS||tc>=INV_COLS||invGrid[tr][tc]!=0) ok=false;
                        }
            }
            if (ok) {
                for(int r=0;r<hi.baseItem.gridHeight;r++)
                    for(int c=0;c<hi.baseItem.gridWidth;c++)
                        if(hi.baseItem.shape[r][c]==1) invGrid[hr+r][hc+c]=hi.baseItem.id;
                hi.isPlaced = true;
                totalMoney += hi.baseItem.price;
                heldIndex = -1;
            }
        }
    }

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_TAB)) {
        //move placed items to bagitems, discard unplaced
        for (const auto& item : currentLoot) {
            if (item.isPlaced) {
                bagItems.push_back(item);
            }
        }
        currentLoot.clear();
        state = STATE_STEALTH;
    }
}

void Game::DrawInventory() {
    ClearBackground({20, 20, 35, 255});
    DrawText("LOOT THE CHEST", 50, 20, 30, (Color){255,215,0,255});
    DrawText("Fit as much as you can! R: Rotate | Right Click: Cancel | ESC: Done", 50, 60, 16, GRAY);
    DrawText("Left Click: Pick up / Place. Unplaced items are left behind when you press ESC.", 50, 82, 16, GRAY);

    int gridStartX = 50, gridStartY = 150;

    for (int r=0; r<INV_ROWS; r++) {
        for (int c=0; c<INV_COLS; c++) {
            int px = gridStartX + c*(cellSize+spacing);
            int py = gridStartY + r*(cellSize+spacing);
            Rectangle cb = {(float)px,(float)py,(float)cellSize,(float)cellSize};
            if (invGrid[r][c] != 0) {
                Color fc = DARKGRAY;
                for (const auto& it : bagItems) if (it.baseItem.id == invGrid[r][c]) { fc = it.baseItem.color; break; }
                for (const auto& it : currentLoot) if (it.baseItem.id == invGrid[r][c]) { fc = it.baseItem.color; break; }
                DrawRectangleRec(cb, fc);
            } else {
                DrawRectangleRec(cb, (Color){50,50,65,255});
            }
            DrawRectangleLinesEx(cb, 2.0f, (Color){80,80,100,255});
        }
    }

    //only draw currentloot unplaced items
    for (int i=0; i<(int)currentLoot.size(); i++) {
        if (!currentLoot[i].isPlaced) {
            InventoryItem& base = currentLoot[i].baseItem;
            Color dc = (heldIndex == i + bagItems.size()) ? ColorAlpha(base.color,0.7f) : base.color;
            for(int r=0;r<base.gridHeight;r++) for(int c=0;c<base.gridWidth;c++) {
                if(base.shape[r][c]==1) {
                    float dx=currentLoot[i].currentPos.x+c*(cellSize+spacing);
                    float dy=currentLoot[i].currentPos.y+r*(cellSize+spacing);
                    DrawRectangle(dx,dy,cellSize,cellSize,dc);
                    DrawRectangleLines(dx,dy,cellSize,cellSize,BLACK);
                }
            }
            if (heldIndex != i + bagItems.size()) {
                float labelY = currentLoot[i].homePos.y + base.gridHeight*(cellSize+spacing) + 2;
                DrawText(TextFormat("%s $%d", base.name, base.price),
                         currentLoot[i].homePos.x, labelY, 14, LIGHTGRAY);
            }
        }
    }

    DrawText(TextFormat("Bag Value: $%d / $%d", totalMoney, quota), 50, 120, 20, (totalMoney>=quota)?(Color){100,255,100,255}:(Color){255,100,100,255});
}

//level clear
void Game::UpdateLevelClear() {
    if (IsKeyPressed(KEY_ENTER)) {
        levelNum++;
        SetupLevel();
        state = STATE_STEALTH;
    }
}
void Game::DrawLevelClear() {
    ClearBackground({10, 25, 10, 255});
    const char* t = "LEVEL CLEARED!";
    DrawText(t, 512-MeasureText(t,50)/2, 150, 50, (Color){100,255,100,255});
    DrawText(TextFormat("You secured $%d (Quota: $%d)", totalMoney, quota), 512-MeasureText("You secured $000 (Quota: $000)",20)/2, 250, 20, LIGHTGRAY);
    const char* p = "[ Press ENTER for Next Level ]";
    float a = (sinf(GetTime()*3)+1)/2;
    DrawText(p, 512-MeasureText(p,20)/2, 350, 20, ColorAlpha(WHITE, 0.4f+a*0.6f));
}

//win
void Game::UpdateWin() {
    if (IsKeyPressed(KEY_ENTER)) state = STATE_MENU;
}
void Game::DrawWin() {
    ClearBackground({10, 25, 10, 255});
    const char* t = "YOU BEAT THE GAME!";
    DrawText(t, 512-MeasureText(t,50)/2, 150, 50, (Color){100,255,100,255});

    float y = 260;
    DrawText("Stolen Goods from Final Level:", 350, y, 22, WHITE); y += 35;
    for (auto& it : bagItems) {
        if (it.isPlaced) {
            DrawText(TextFormat("  %s - $%d", it.baseItem.name, it.baseItem.price), 350, y, 20, LIGHTGRAY);
            y += 28;
            if (y > 600) { DrawText("  ...and more!", 350, y, 20, LIGHTGRAY); break; }
        }
    }
    y += 15;
    DrawText(TextFormat("TOTAL HAUL: $%d", totalMoney), 350, y, 28, (Color){255,215,0,255});
    y += 60;
    const char* p = "[ Press ENTER to return to menu ]";
    float a = (sinf(GetTime()*3)+1)/2;
    DrawText(p, 512-MeasureText(p,20)/2, 700, 20, ColorAlpha(WHITE, 0.4f+a*0.6f));
}

//game over
void Game::UpdateGameOver() {
    if (IsKeyPressed(KEY_ENTER)) { SetupLevel(); state = STATE_STEALTH; }
    if (IsKeyPressed(KEY_ESCAPE)) state = STATE_MENU;
}
void Game::DrawGameOver() {
    ClearBackground({30, 10, 10, 255});
    const char* t = "YOU WERE CAUGHT!";
    DrawText(t, 512-MeasureText(t,50)/2, 280, 50, (Color){255,80,80,255});
    const char* s = "The guard spotted you...";
    DrawText(s, 512-MeasureText(s,22)/2, 350, 22, (Color){200,150,150,255});
    DrawText("[ ENTER: Try Again  |  ESC: Main Menu ]",
             512-MeasureText("[ ENTER: Try Again  |  ESC: Main Menu ]",18)/2, 420, 18, GRAY);
}

//main loop
void Game::Run() {
    Init();
    while (!WindowShouldClose()) {
        switch (state) {
            case STATE_MENU:      UpdateMenu(); break;
            case STATE_INTRO:     UpdateIntro(); break;
            case STATE_TUTORIAL:  UpdateTutorial(); break;
            case STATE_STEALTH:   UpdateStealth(); break;
            case STATE_INVENTORY: UpdateInventory(); break;
            case STATE_LEVEL_CLEAR: UpdateLevelClear(); break;
            case STATE_WIN:       UpdateWin(); break;
            case STATE_GAME_OVER: UpdateGameOver(); break;
        }
        BeginDrawing();
        switch (state) {
            case STATE_MENU:      DrawMenu(); break;
            case STATE_INTRO:     DrawIntro(); break;
            case STATE_TUTORIAL:  DrawTutorial(); break;
            case STATE_STEALTH:   DrawStealth(); break;
            case STATE_INVENTORY: DrawInventory(); break;
            case STATE_LEVEL_CLEAR: DrawLevelClear(); break;
            case STATE_WIN:       DrawWin(); break;
            case STATE_GAME_OVER: DrawGameOver(); break;
        }
        EndDrawing();
    }
}
