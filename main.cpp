#include <iostream>
#include "raylib.h"

const int ScreenHeight = 600;
const int ScreenWidth = 1280;

int playerScore = 0;
int CPUscore = 0;

struct ball {
    float x = 0.f, y = 0.f;
    float speedX = 0.f, speedY = 0.f;
    int radius = 10;
    Color tint = WHITE;

    float resetTimer = 0.f;
    bool resetting = false;

    void draw() {
        if (!resetting)
            DrawCircle(x, y, radius, tint);
    }

    void resetBall() {
        x = ScreenWidth / 2;
        y = ScreenHeight / 2;
        resetting = true;
    }

    void update() {
        if (resetting) {
            resetTimer += GetFrameTime();

            if (resetTimer >= 3.f) {
                resetTimer = 0.f;
                resetting = false;
            }
            return;
        }

        x += speedX * GetFrameTime();
        y += speedY * GetFrameTime();

        if (y - radius <= 0) {
            y = radius;
            speedY *= -1;
        }
        else if (y + radius >= ScreenHeight) {
            y = ScreenHeight - radius;
            speedY *= -1;
        }

        if (x + radius >= ScreenWidth) {
            CPUscore++;
            resetBall();
            return;
        }
        else if (x - radius <= 0) {
            playerScore++;
            resetBall();
            return;
        }
    }
};

struct paddle {
    float x = 0.f, y = 0.f;
    float width = 20.f, height = 120.f;
    float speed = 0.f;

    void draw() {
        DrawRectangle(x, y, width, height, WHITE);
    }
    void update() {
        if (IsKeyDown(KEY_W)) y -= speed * GetFrameTime();
        if (IsKeyDown(KEY_S)) y += speed * GetFrameTime();

        if (y < 0) y = 0;
        if (y + height > ScreenHeight) y = ScreenHeight - height;
    }
};

struct CPUpaddle : public paddle {

    void update(int ballY) {
        if (y + height / 2 > ballY) {
            y -= speed * GetFrameTime();
        }
        else if (y + height / 2 < ballY) {
            y += speed * GetFrameTime();
        }

        paddle::update();
    }
};

int main() {

    InitWindow(ScreenWidth, ScreenHeight, "Pong");
    SetTargetFPS(60);

    ball pong;

    pong.x = ScreenWidth / 2;
    pong.y = ScreenHeight / 2;
    pong.radius = 10;
    pong.tint = WHITE;
    pong.speedX = 400.0f;
    pong.speedY = 400.0f;

    paddle player;

    player.x = 20;
    player.y = ScreenHeight / 2 - player.height / 2;
    player.speed = 260.f;

    CPUpaddle cpu;

    cpu.x = ScreenWidth - 40;
    cpu.y = ScreenHeight / 2 - cpu.height / 2;
    cpu.speed = 295.f;

    while (WindowShouldClose() == false) {

        pong.update();
        player.update();
        cpu.update(pong.y);

        if (CheckCollisionCircleRec(Vector2{ pong.x, pong.y }, pong.radius, Rectangle{ player.x, player.y, player.width, player.height })) {
            pong.speedX *= -1;
        }

        if (CheckCollisionCircleRec(Vector2{ pong.x, pong.y }, pong.radius, Rectangle{ cpu.x, cpu.y, cpu.width, cpu.height })) {
            pong.speedX *= -1;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        pong.draw();
        player.draw();
        cpu.draw();

        DrawRectangle(ScreenWidth / 2, 0, 5, ScreenHeight, WHITE);

        DrawText(TextFormat("%i", CPUscore), ScreenWidth / 4 - 20, 40, 80, WHITE);
        DrawText(TextFormat("%i", playerScore), 3 * ScreenWidth / 4 - 20, 40, 80, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
