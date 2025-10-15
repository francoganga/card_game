#include "game.h"
#include "renderer.h"
#include <stdio.h>
#include <stdbool.h>
#include "raylib.h"
#include "ui.h"
#include "animation.h"


bool CheckCollisionPointRotatedRec(Vector2 point, Rectangle rect, Vector2 origin, float rotationDeg) {
    // Convert to radians for math functions
    float rotation = rotationDeg * DEG2RAD;

    // Translate point relative to origin
    float dx = point.x - origin.x;
    float dy = point.y - origin.y;

    // Rotate point by -rotation
    float cosr = cosf(-rotation);
    float sinr = sinf(-rotation);

    Vector2 rotated = {
        dx * cosr - dy * sinr + origin.x,
        dx * sinr + dy * cosr + origin.y
    };

    // Now use raylib’s built-in AABB check
    return CheckCollisionPointRec(rotated, rect);
}

void resetCards(GameState* gs, RenderState* rs)
{
    int gap = 20;

    int sh = GetScreenHeight();
    int sw = GetScreenWidth();

    for (int i = 0; i < rs->hand_size; ++i)
    {

        int hand_container_width = (gs->player.hand_size - 1) * gap + gs->player.hand_size * CARD_WIDTH;
        float x = sw/2 - hand_container_width/2 + CARD_WIDTH * i + gap * i + CARD_WIDTH/2;
        float y = sh - 20 - CARD_HEIGHT/2;

        CardView card_view = {
            .id = i,
            .position = { x, y },
            .width = CARD_WIDTH,
            .height = CARD_HEIGHT,
            .color = DARKBLUE,
        };

        rs->hand[i] = card_view;
    }

}

int main() {

    // game logic
    GameState gs = {0};
    RenderState rs = {0};
    initializePlayerDeckIronClad(&gs.player);
    initBattle(&gs.player);
    drawCards(&gs.player);
    //--

    InitWindow(800, 600, "example");
    InitRenderState(&gs, &rs);
    SetTargetFPS(60);

    rs.dragging_idx = -1;


    while(!WindowShouldClose()) {


        ProcessEvents(&gs, &rs);


        BeginDrawing();

        RenderGame(&gs, &rs);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

Vector2 rotatePoint(Vector2 point, Vector2 center, float rotationDeg) {
    float rad = -rotationDeg * DEG2RAD; // negative to "unrotate"
    float cosR = cosf(rad);
    float sinR = sinf(rad);

    Vector2 result;
    result.x = cosR * (point.x - center.x) - sinR * (point.y - center.y) + center.x;
    result.y = sinR * (point.x - center.x) + cosR * (point.y - center.y) + center.y;
    return result;
}


int main2() {

    InitWindow(800, 600, "example");

    SetTargetFPS(60);

    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        Vector2 orig = { GetScreenWidth()/2, GetScreenHeight()/2 };

        int width = 180;
        int height = 240;

        Rectangle rect = {
            .x = orig.x,
            .y = orig.y,
            .width = width,
            .height = height,
        };

        Color color = RED;

        Vector2 center = {width/2, height/2};

        //DrawRectangleRec(rect, DARKBLUE);

        Vector2 mp = GetMousePosition();

        Vector2 rotated = rotatePoint(GetMousePosition(), orig, 10);

        // Rectangle box = {
        //     .x = rect.x - rect.width/2,
        //     .y = rect.y - rect.height/2,
        //     .width = rect.width,
        //     .height = rect.height
        // };

        // if (CheckCollisionPointRec(rotated, box))
        // {
        //     color = WHITE;
        //
        // }

        //DrawRectanglePro(outline, center, 10, WHITE);
        DrawRectanglePro(rect, center, 10, color);

        Rectangle corrected = rect;
        corrected.x = rect.x - rect.width/2;
        corrected.y = rect.y - rect.height/2;

        DrawRectangleLinesEx(corrected, 3, WHITE);
        // DrawRectanglePro(rect, (Vector2){100, 100}, 90, RED);
        // DrawRectanglePro(rect, (Vector2){100, 100}, 180, RED);

        DrawCircleV(orig, 10, WHITE);


        DrawLineV((Vector2){GetScreenWidth()/2, 0}, (Vector2){GetScreenWidth()/2, GetScreenHeight()}, WHITE);
        DrawLineV(
                (Vector2){0, GetScreenHeight()/2},
                (Vector2){GetScreenWidth(), GetScreenHeight()/2},
                WHITE
                );



        char buf[100];

        snprintf(buf, sizeof(buf), "(%f, %f)", mp.x, mp.y);

        DrawText(buf, 10, 10, 20, WHITE);


        DrawCircleV(rotated, 10, WHITE);



        EndDrawing();

    }

    CloseWindow();

    return 0;
}
