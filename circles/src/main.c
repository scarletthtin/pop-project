#include "raylib.h"
#include <math.h>

#define SCREEN_W 512
#define SCREEN_H 512
#define MAX_ENEMIES 7
#define MAX_LIVES 3

typedef struct
{
    Vector2 pos;
    float radius;
    float speed;
    bool active;
} Enemy;

typedef enum
{
    STATE_MENU,
    STATE_PLAYING,
    STATE_GAME_OVER
} GameState;

// Reset enemies
static void ResetEnemies(Enemy enemies[MAX_ENEMIES])
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        enemies[i].radius = 12 + i * 2;
        enemies[i].pos = (Vector2){
            (float)GetRandomValue(30, SCREEN_W - 30),
            (float)GetRandomValue(-500, -50)
        };
        enemies[i].speed = 120 + i * 18;
        enemies[i].active = true;
    }
}

// Reset game
static void ResetGame(Vector2 *playerPos,
                      float *playerRadius,
                      Enemy enemies[MAX_ENEMIES],
                      int *score,
                      int *lives,
                      float *scoreTimer,
                      GameState *gameState)
{
    *playerPos = (Vector2){ SCREEN_W / 2.0f, SCREEN_H - 70.0f };
    *playerRadius = 18.0f;

    ResetEnemies(enemies);

    *score = 0;
    *lives = MAX_LIVES;
    *scoreTimer = 0.0f;
    *gameState = STATE_PLAYING;
}

// Player movement
static void UpdatePlayer(Vector2 *playerPos, float playerRadius, float playerSpeed, float dt)
{
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  playerPos->x -= playerSpeed * dt;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) playerPos->x += playerSpeed * dt;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))    playerPos->y -= playerSpeed * dt;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))  playerPos->y += playerSpeed * dt;

    if (playerPos->x < playerRadius) playerPos->x = playerRadius;
    if (playerPos->x > SCREEN_W - playerRadius) playerPos->x = SCREEN_W - playerRadius;
    if (playerPos->y < playerRadius) playerPos->y = playerRadius;
    if (playerPos->y > SCREEN_H - playerRadius) playerPos->y = SCREEN_H - playerRadius;
}

// Enemy movement
static void UpdateEnemies(Enemy enemies[MAX_ENEMIES], float dt)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemies[i].active) continue;

        enemies[i].pos.y += enemies[i].speed * dt;

        if (enemies[i].pos.y - enemies[i].radius > SCREEN_H)
        {
            enemies[i].pos.y = (float)GetRandomValue(-320, -50);
            enemies[i].pos.x = (float)GetRandomValue(30, SCREEN_W - 30);
        }
    }
}

// Lava background
static void DrawLavaBackground(float time)
{
    ClearBackground((Color){16, 6, 6, 255});

    for (int i = 0; i < SCREEN_W; i += 32)
    {
        float wave = sinf((time * 0.8f) + i * 0.04f) * 8.0f;
        DrawRectangle(i, SCREEN_H - 120 + (int)wave, 32, 120, (Color){85, 18, 0, 255});
    }

    for (int i = 0; i < SCREEN_W; i += 24)
    {
        float wave = sinf((time * 1.5f) + i * 0.07f) * 10.0f;
        DrawRectangle(i, SCREEN_H - 85 + (int)wave, 24, 85, (Color){180, 45, 0, 255});
    }

    for (int i = 0; i < SCREEN_W; i += 18)
    {
        float wave = sinf((time * 2.2f) + i * 0.09f) * 7.0f;
        DrawRectangle(i, SCREEN_H - 55 + (int)wave, 18, 55, (Color){255, 110, 0, 255});
    }

    for (int i = 0; i < SCREEN_W; i += 40)
    {
        float wave = sinf((time * 2.7f) + i * 0.12f) * 4.0f;
        DrawCircle(i + 10, SCREEN_H - 35 + (int)wave, 6, (Color){255, 200, 50, 180});
    }
}

// Fireballs
static void DrawEnemies(Enemy enemies[MAX_ENEMIES], float glowTime)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemies[i].active) continue;

        float pulse = (sinf(glowTime + i * 0.7f) + 1.0f) * 0.5f;

        Color outerGlow = (Color){255, 20, 20, (unsigned char)(25 + pulse * 25)};
        Color midGlow   = (Color){255, 90, 0,  (unsigned char)(70 + pulse * 35)};
        Color innerGlow = (Color){255, 180, 0, 220};
        Color coreColor = (Color){255, 45, 35, 255};

        DrawCircleV(enemies[i].pos, enemies[i].radius + 11, outerGlow);
        DrawCircleV(enemies[i].pos, enemies[i].radius + 7, midGlow);
        DrawCircleV(enemies[i].pos, enemies[i].radius + 3, innerGlow);
        DrawCircleV(enemies[i].pos, enemies[i].radius, coreColor);
        DrawCircleLines((int)enemies[i].pos.x, (int)enemies[i].pos.y, enemies[i].radius, YELLOW);
    }
}

int main(void)
{
    InitWindow(SCREEN_W, SCREEN_H, "Firefall Frenzy");
    SetTargetFPS(60);

    Vector2 playerPos = (Vector2){ SCREEN_W / 2.0f, SCREEN_H - 70.0f };
    float playerRadius = 18.0f;
    float playerSpeed = 260.0f;

    Enemy enemies[MAX_ENEMIES] = {0};

    int score = 0;
    int lives = MAX_LIVES;
    float scoreTimer = 0.0f;
    float glowTime = 0.0f;
    float hitFlashTimer = 0.0f;

    GameState gameState = STATE_MENU;

    ResetEnemies(enemies);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        float time = (float)GetTime();

        glowTime += dt * 4.0f;

        if (hitFlashTimer > 0.0f)
        {
            hitFlashTimer -= dt;
        }

        if (gameState == STATE_MENU)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                ResetGame(&playerPos, &playerRadius, enemies, &score, &lives, &scoreTimer, &gameState);
            }
        }
        else if (gameState == STATE_PLAYING)
        {
            UpdatePlayer(&playerPos, playerRadius, playerSpeed, dt);
            UpdateEnemies(enemies, dt);

            scoreTimer += dt;
            if (scoreTimer >= 0.20f)
            {
                score += 1;
                scoreTimer = 0.0f;
            }

            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                if (!enemies[i].active) continue;

                if (CheckCollisionCircles(playerPos, playerRadius, enemies[i].pos, enemies[i].radius))
                {
                    lives--;
                    hitFlashTimer = 0.18f;

                    enemies[i].pos.y = (float)GetRandomValue(-320, -50);
                    enemies[i].pos.x = (float)GetRandomValue(30, SCREEN_W - 30);

                    if (lives <= 0)
                    {
                        gameState = STATE_GAME_OVER;
                    }
                }
            }
        }
        else if (gameState == STATE_GAME_OVER)
        {
            if (IsKeyPressed(KEY_R))
            {
                ResetGame(&playerPos, &playerRadius, enemies, &score, &lives, &scoreTimer, &gameState);
            }
        }

        BeginDrawing();
        DrawLavaBackground(time);

        if (gameState == STATE_MENU)
        {
            DrawText("FIREFALL FRENZY", 82, 120, 36, ORANGE);
            DrawText("Press ENTER to Start", 125, 280, 24, SKYBLUE);
        }
        else
        {
            DrawEnemies(enemies, glowTime);

            DrawCircleV(playerPos, playerRadius + 6, (Color){100, 180, 255, 50});
            DrawCircleV(playerPos, playerRadius, SKYBLUE);

            DrawText(TextFormat("Score: %d", score), 16, 16, 24, RAYWHITE);

            // SIMPLE LIFE CIRCLES
            for (int i = 0; i < MAX_LIVES; i++)
            {
                float x = 360 + i * 40;
                float y = 30;

                // dark background circle
                DrawCircle(x, y, 10, (Color){60, 20, 20, 255});

                // red circle if alive
                if (i < lives)
                {
                    DrawCircle(x, y, 10, RED);
                }
            }

            if (hitFlashTimer > 0.0f)
            {
                DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){255, 0, 0, 60});
            }

            if (gameState == STATE_GAME_OVER)
            {
                DrawText("GAME OVER", 145, 200, 36, RAYWHITE);
                DrawText("Press R to Restart", 120, 260, 24, SKYBLUE);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}