#ifndef H_RENDERER
#define H_RENDERER

#include<stdbool.h>
#include "common.h"
#include "ui.h"
#include "raylib.h"
#include "game.h"

typedef struct {
    int id;
    Vector2 position;
    Color color;
    float scale;
    float rotation;

    float width;
    float height;

    bool updated_hover;

} CardView;

typedef struct {
    CardView hand[MAX_HAND_SIZE];
    int hand_size;
    int dragging_idx;
    int selecting_idx;
    Vec2 drag_offset;
    //CardAnimation animations[MAX_HAND_SIZE];
} RenderState;


void ProcessEvents(GameState *gs, RenderState *rs);
void InitRenderState(GameState *gs, RenderState *rs);
void RenderGame(GameState *gs, RenderState *rs);

#endif
