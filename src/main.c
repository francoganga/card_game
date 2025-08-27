#include "game.h"
#include <stdio.h>
#include <stdbool.h>
#include "raylib.h"
#include "ui.h"
#include "renderer.h"


void initRenderState(GameState* gs)
{

    int gap = 20;

    int sh = GetScreenHeight();
    int sw = GetScreenWidth();

    for (int i = 0; i < gs->player.hand_size; ++i)
    {

        int hand_container_width = (gs->player.hand_size - 1) * gap + gs->player.hand_size * CARD_WIDTH;
        float x = sw/2 - hand_container_width/2 + CARD_WIDTH * i + gap * i;
        float y = sh - 20 - CARD_HEIGHT;

        CardView card_view = {
            .id = i,
            .position = { x, y },
            .width = CARD_WIDTH,
            .height = CARD_HEIGHT,
            .color = DARKBLUE,
        };

        gs->render_state.hand[gs->render_state.hand_size++] = card_view;
    }
}

void resetCards(GameState* gs)
{
    int gap = 20;

    int sh = GetScreenHeight();
    int sw = GetScreenWidth();

    for (int i = 0; i < gs->render_state.hand_size; ++i)
    {

        int hand_container_width = (gs->render_state.hand_size - 1) * gap + gs->render_state.hand_size * CARD_WIDTH;
        float x = sw/2 - hand_container_width/2 + CARD_WIDTH * i + gap * i;
        float y = sh - 20 - CARD_HEIGHT;

        CardView card_view = {
            .id = i,
            .position = { x, y },
            .width = CARD_WIDTH,
            .height = CARD_HEIGHT,
            .color = DARKBLUE,
        };

        gs->render_state.hand[i] = card_view;
    }

}

int main() {

    // game logic
    GameState gs = {0};
    initializePlayerDeckIronClad(&gs.player);
    initBattle(&gs.player);
    drawCards(&gs.player);
    //--

    InitWindow(800, 600, "example");
    initRenderState(&gs);
    SetTargetFPS(60);

    gs.render_state.dragging_idx = -1;


    while(!WindowShouldClose()) {

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            for (int i = 0; i < gs.render_state.hand_size; ++i)
            {
                CardView card_view = gs.render_state.hand[i];

                Rectangle rect = {
                    .x = card_view.position.x,
                    .y = card_view.position.y,
                    .width = card_view.width,
                    .height = card_view.height,
                };

                if (CheckCollisionPointRec(GetMousePosition(), rect) && gs.render_state.dragging_idx < 0)
                {
                    Vector2 mp = GetMousePosition();
                    gs.render_state.dragging_idx = i;
                    gs.render_state.hand[i].isDragging = true;

                    Vec2 offset = {mp.x - card_view.position.x, mp.y - card_view.position.y};

                    gs.render_state.drag_offset = offset;
                }
            }
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            gs.render_state.hand[gs.render_state.dragging_idx].isDragging = false;
            gs.render_state.dragging_idx = -1;
            resetCards(&gs);
        }

        if (gs.render_state.dragging_idx >= 0)
        {

            Vector2 mp = GetMousePosition();
            Vec2 offset = gs.render_state.drag_offset;
            Vec2 new_position = {mp.x - offset.x, mp.y - offset.y };
            gs.render_state.hand[gs.render_state.dragging_idx].position = new_position;
            gs.render_state.hand[gs.render_state.dragging_idx].color = LIME;

            int sh = GetScreenHeight();

            if (new_position.y + CARD_HEIGHT < sh - 200)
            {
                gs.render_state.hand[gs.render_state.dragging_idx].color = YELLOW;
            }

        }


        BeginDrawing();

        ClearBackground(BLACK);

        for (int i = 0; i < gs.render_state.hand_size; ++i)
        {
            if (gs.render_state.dragging_idx != i) draw_card(&gs.render_state.hand[i]);
        }


        if (gs.render_state.dragging_idx >= 0)
        {
            draw_card(&gs.render_state.hand[gs.render_state.dragging_idx]);
        }


        //TraceLog(LOG_INFO, "drag_id=%d", gs.ui_state.drag_id);

        int sw = GetScreenWidth();
        int sh = GetScreenHeight();

        int edge = sh - 200;


        Vector2 start = {0, edge};
        Vector2 end = {sw, edge};

        DrawLineV(start, end, RED);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
