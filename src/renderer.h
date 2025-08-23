#ifndef H_RENDERER
#define H_RENDERER

#include<stdbool.h>
#include "common.h"
#include "ui.h"

typedef struct {
    Vec2 position;
    bool isHovering;
    bool isDragging;

    float width;
    float height;

} CardView;

void ui_begin(UIState* ui);
void ui_end(UIState* ui);
void update_card(UIState* ui, CardView* card_view);

#endif
