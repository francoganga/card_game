#include "renderer.h"

#include "raylib.h"
#include <stdio.h>
#include "animation.h"
#include <assert.h>


void reset_card(CardView *card)
{
    card->color = DARKBLUE;
    card->scale = 1;
    card->updated_hover = false;
    card->color = DARKBLUE;
    // card->width = CARD_WIDTH;
    // card->height = CARD_HEIGHT;
}

Rectangle card_to_rect(CardView card)
{
    return (Rectangle) {
        .x = card.position.x - card.width/2,
        .y = card.position.y - card.height/2,
        .width = card.width,
        .height = card.height,
    };
}

void ProcessEvents(GameState *gs, RenderState *rs)
{
    for (int i = 0; i < rs->hand_size; ++i)
    {
        CardView *card = &rs->hand[i];

        // hover
        if (CheckCollisionPointRec(GetMousePosition(), card_to_rect(*card)) && gs->state == STATE_IDLE)
        {
            card->color = BEIGE;
            if (!card->updated_hover)
            {
            }

            card->updated_hover = true;
        }
        else
        {
            card->updated_hover = false;
            card->color = DARKBLUE;
            reset_card(card);
        }
    }
    //--------


    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < rs->hand_size; ++i)
        {
            CardView card_view = rs->hand[i];

            if (gs->state != STATE_SELECTING)
            {
                if (CheckCollisionPointRec(GetMousePosition(), card_to_rect(card_view)) && gs->state != STATE_DRAGGING)
                {
                    gs->state = STATE_DRAGGING;
                    Vector2 mp = GetMousePosition();
                    rs->dragging_idx = i;

                    Vector2 offset = {mp.x - card_view.position.x, mp.y - card_view.position.y};

                    rs->drag_offset = (Vec2){offset.x, offset.y};
                }
            }
        }
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && gs->state != STATE_SELECTING)
    {
        gs->state = STATE_IDLE;
        rs->dragging_idx = -1;
        //resetCards(&gs);
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT) && gs->state == STATE_SELECTING)
    {
        gs->state = STATE_IDLE;
        rs->dragging_idx = -1;
        //resetCards(&gs);
    }

    if (rs->dragging_idx >= 0 && gs->state != STATE_SELECTING)
    {

        CardView *card = &rs->hand[rs->dragging_idx];
        Vector2 mp = GetMousePosition();
        Vector2 offset = (Vector2){rs->drag_offset.x, rs->drag_offset.y};

        Vector2 new_position = {mp.x - offset.x, mp.y - offset.y };

        rs->hand[rs->dragging_idx].position = new_position;
        rs->hand[rs->dragging_idx].color = LIME;

        int sh = GetScreenHeight();

        if (new_position.y + card->height/2 < sh - 200)
        {
            card->color = YELLOW;
            //startSelecting(gs);
        }

    }

    // updateAnimations(&gs, GetFrameTime());
}


void draw_card(CardView *card)
{
    int x = card->position.x;
    int y = card->position.y;

    Rectangle card_rect = {
        .x = x,
        .y = y,
        .width = card->width,
        .height = card->height,
    };

    char buf[10];


    snprintf(buf, sizeof(buf), "%d", card->id);

    DrawRectanglePro(card_rect, (Vector2){card->width/2, card->height/2}, card->rotation, card->color);
    //DrawRectangleLinesEx(card_rect, 3, WHITE);
    DrawText(buf, x + 10, y + 10, 10, WHITE);
    //DrawCircleV((Vector2) {card->position.x, card->position.y}, 5, RAYWHITE);
    // DrawLineV(
    //         (Vector2){card->position.x, card->position.y - card->height/2},
    //         (Vector2){card->position.x, card->position.y + card->height/2},
    //         WHITE
    //         );
    //
    // DrawLineV(
    //         (Vector2){card->position.x - card->width/2, card->position.y},
    //         (Vector2){card->position.x + card->width/2, card->position.y},
    //         WHITE
    //         );
}


void RenderGame(GameState *gs, RenderState *rs)
{

    ClearBackground(BLACK);

    for (int i = 0; i < rs->hand_size; ++i)
    {
        if (rs->dragging_idx != i) draw_card(&rs->hand[i]);
    }


    if (rs->dragging_idx >= 0)
    {
        draw_card(&rs->hand[rs->dragging_idx]);
    }


    //TraceLog(LOG_INFO, "drag_id=%d", gs.ui_state.drag_id);

    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    int edge = sh - 200;


    Vector2 start = {0, edge};
    Vector2 end = {sw, edge};

    DrawLineV(start, end, RED);

    Vector2 mp = GetMousePosition();

    char buf[100];

    snprintf(buf, sizeof(buf), "(%f, %f)", mp.x, mp.y);

    DrawText(buf, 10, 10, 20, WHITE);


    if (gs->state == STATE_SELECTING)
    {
        CardView *card = &rs->hand[rs->selecting_idx];

        Vector2 start = {card->position.x + CARD_WIDTH/2, card->position.y + CARD_HEIGHT/2};

        Vector2 end = GetMousePosition();

        DrawLineV(start, end, SKYBLUE);

        //--------
        int sh = GetScreenHeight();
        int edge = sh - 200;

        Vector2 mp = GetMousePosition();

        if (mp.y > edge) gs->state = STATE_IDLE;
    }


    int gap = 20;

    int hand_container_width = (gs->player.hand.size - 1) * gap + gs->player.hand.size * CARD_WIDTH;
    float x = sw/2 - hand_container_width/2;
    float y = sh - 20 - CARD_HEIGHT;

    Rectangle container = { x, y, hand_container_width, CARD_HEIGHT};

    DrawRectangleLinesEx(container, 1, RED);



}

void InitRenderState(GameState* gs, RenderState* rs)
{

    int gap = 20;

    int sh = GetScreenHeight();
    int sw = GetScreenWidth();

    for (u32 i = 0; i < gs->player.hand.size; ++i)
    {

        int hand_container_width = (gs->player.hand.size - 1) * gap + gs->player.hand.size * CARD_WIDTH;
        float x = sw/2 - hand_container_width/2 + CARD_WIDTH * i + gap * i + CARD_WIDTH/2;
        float y = sh - 20 - CARD_HEIGHT + CARD_HEIGHT/2;

        CardView card_view = {
            .id = i,
            .position = { x, y },
            .width = CARD_WIDTH,
            .height = CARD_HEIGHT,
            .color = DARKBLUE,
        };

        rs->hand[rs->hand_size++] = card_view;
    }
}
