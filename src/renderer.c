#include "renderer.h"

#include "raylib.h"
#include<stdio.h>


void draw_card(CardView* card_view)
{

    Color color = card_view->color;

    Rectangle card_rect = {
        .x = card_view->position.x,
        .y = card_view->position.y,
        .width = CARD_WIDTH,
        .height = CARD_HEIGHT,
    };

    char buf[10];


    snprintf(buf, sizeof(buf), "%d", card_view->id);

    DrawRectangleRec(card_rect, color);
    DrawRectangleLinesEx(card_rect, 3, WHITE);
    DrawText(buf, card_view->position.x + 10, card_view->position.y + 10, 10, WHITE);
}

void ui_begin(UIState* ui)
{
    Vector2 mp = GetMousePosition();

    ui->mouse_pos      = (Vec2){mp.x, mp.y};
    ui->mouse_down     = 0;
    ui->mouse_pressed  = 0;
    ui->mouse_released = 0;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) ui->mouse_down |= UI_MOUSE_BUTTON_LEFT;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ui->mouse_pressed |= UI_MOUSE_BUTTON_LEFT;
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) ui->mouse_released |= UI_MOUSE_BUTTON_LEFT;


    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) ui->mouse_down |= UI_MOUSE_BUTTON_RIGHT;
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) ui->mouse_pressed |= UI_MOUSE_BUTTON_RIGHT;
    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) ui->mouse_released |= UI_MOUSE_BUTTON_RIGHT;

    if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) ui->mouse_down |= UI_MOUSE_BUTTON_MIDDLE;
    if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) ui->mouse_pressed |= UI_MOUSE_BUTTON_MIDDLE;
    if (IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE)) ui->mouse_released |= UI_MOUSE_BUTTON_MIDDLE;
}

void ui_end(UIState* ui)
{
    ui->last_active_id = ui->active_id;
    ui->last_hover_id  = ui->hover_id;
    ui->last_mouse_pos = ui->mouse_pos;

    if (!ui->updated_hover) ui->hover_id = 0;
    ui->updated_hover = false;


    if (!ui->updated_active)
    {
        ui->active_id = 0;
    }
	ui->updated_active = false;
}

void update_card(UIState* ui, CardView* card_view)
{

    Rectangle rect  = {
        .x = card_view->position.x,
        .y = card_view->position.y,
        .width = card_view->width,
        .height = card_view->height,
    };

    bool hovered = CheckCollisionPointRec((Vector2){ui->mouse_pos.x, ui->mouse_pos.y}, rect);

    u8 allowed_buttons = UI_MOUSE_BUTTON_LEFT;

    u8 mouse_pressed = ui->mouse_pressed & allowed_buttons;
    u8 mouse_down = ui->mouse_down & allowed_buttons;

    u64 id = (u64) card_view;

    if (hovered && (!mouse_down || ui->active_id == id) && ui->hover_id != id)
    {
        ui->hover_id = id;
        ui->updated_hover = true;
    }

    if (ui->active_id == id)
    {
        if (mouse_pressed && (!hovered || !mouse_down))
        {

            ui->active_id = id;
            ui->updated_active = true;
        }
        else 
        {
            printf("(%d | %d) & %d\n", ui->mouse_down, ui->mouse_pressed, UI_MOUSE_BUTTON_LEFT);
            if ((ui->mouse_down | ui->mouse_pressed) & UI_MOUSE_BUTTON_LEFT)
            {
                card_view->isDragging = true;
            }

        }

    }

    if (ui->hover_id == id)
    {
        ui->updated_hover = true;
        if (mouse_pressed && ui->active_id != id)
        {
            ui->active_id = id;
            ui->updated_active = true;

        }
        else if (!hovered)
        {
            ui->hover_id = 0;
            ui->updated_hover = true;
        }

    }

}

