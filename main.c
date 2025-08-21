#include "game.h"
#include <stdio.h>
#include <stdbool.h>
#include "raylib.h"
#include "ui.h"


int main() {

    // game logic
    GameState gs = {0};
    initializePlayerDeckIronClad(&gs.player);
    initBattle(&gs.player);
    drawCards(&gs.player);
    //--

    InitWindow(800, 600, "example");
    SetTargetFPS(10);


    // render specific things, depends of how im going to handle render resolution.
    int card_width = 60;
    int card_height = 80;
    int gap = 20;
    
    int sh = GetScreenHeight();
    int sw = GetScreenWidth();

    while(!WindowShouldClose()) {
        begin_ui(&gs.ui_state);

        BeginDrawing();

        ClearBackground(BLACK);

        int dragging_idx = -1;

        for (int i = 0; i < gs.player.hand_size; ++i)
        {
            int hand_container_width = (gs.player.hand_size - 1) * gap + gs.player.hand_size * card_width;
            float x = sw/2 - hand_container_width/2 + card_width * i + gap * i;
            float y = sh - 20 - card_height;

            Rectangle card_rect = {
                .x = x,
                .y = y,
                .width = card_width,
                .height = card_height,
            };
            
            u16 result = update_control(&gs.ui_state, (u64) &gs.player.hand[i], card_rect, UI_MOUSE_BUTTON_LEFT);

            if (result & UI_State_Dragging)
            {
                dragging_idx = i;
            }


            if ((u64) &gs.player.hand[i] != gs.ui_state.hover_id)
            {
                DrawRectangleRec(card_rect, DARKBLUE);
            }
        }

        if (dragging_idx > 0)
        {
            int hand_container_width = (gs.player.hand_size - 1) * gap + gs.player.hand_size * card_width;
            float x = sw/2 - hand_container_width/2 + card_width * dragging_idx + gap * dragging_idx;
            float y = sh - 20 - card_height;

            Rectangle card_rect = {
                .x = x,
                .y = y,
                .width = card_width,
                .height = card_height,
            };


            DrawRectangleRec(card_rect, LIME);

        }


        //TraceLog(LOG_INFO, "drag_id=%d", gs.ui_state.drag_id);

        end_ui(&gs.ui_state);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
