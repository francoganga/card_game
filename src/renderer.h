#ifndef H_RENDERER
#define H_RENDERER

#include<stdbool.h>
#include "common.h"
#include "ui.h"
#include "raylib.h"

typedef struct {
    int id;
    Vec2 position;
    Color color;

    float width;
    float height;

} CardView;

typedef struct {
    CardView hand[10];
    int hand_size;
    int dragging_idx;
    Vec2 drag_offset;
} RenderState;

void ui_begin(UIState* ui);
void ui_end(UIState* ui);
void update_card(UIState* ui, CardView* card_view);
void draw_card(CardView* card_view);

#endif
