#ifndef GAME_H
#define GAME_H

#include "cards.h"
#include "common.h"
#include "ui.h"
#include "animation.h"
#include "vector.h"


typedef enum {
    BUF_VULNERABLE,
    BUF_WEAK,
    BUF_FRAIL,
    BUF_POISON,
    BUF_STRENGTH,
    BUF_DEXTERITY,
} BufType;

typedef struct {
    int amount;
    int duration;
    BufType type;
} Buf;

arr_define(Card*, MAX_DECK_SIZE, DrawPile)
arr_define(Card*, MAX_HAND_SIZE, Hand)
arr_define(Card*, MAX_DECK_SIZE, DiscardPile)
arr_define(Card*, MAX_DECK_SIZE, Deck)
arr_define(Buf, MAX_BUFS_SIZE, Bufs)

typedef struct {
    const char* name;
    int hp;
    int max_hp;
    int energy;
    int block;
    DrawPileArray draw_pile;
    // Card* hand[MAX_HAND_SIZE];
    // int hand_size;
    HandArray hand;

    // Card* deck[MAX_DECK_SIZE];
    // int deck_size;
    DeckArray deck;

    // Card* discard[MAX_DECK_SIZE];
    // int discard_size;
    DiscardPileArray discard_pile;
    // Buf bufs[MAX_BUFS_SIZE];
    // int bufs_size;
    BufsArray bufs;
} Entity;

typedef enum {
    STATE_IDLE,
    STATE_DRAGGING,
    STATE_SELECTING,
} State;


#define ANIMATION_FLAGS(X) \
    X(ANIMATION_FLAGS_WIDTH,    0) \
    X(ANIMATION_FLAGS_HEIGHT,   1) \
    X(ANIMATION_FLAGS_POSITION, 2) \
    X(ANIMATION_FLAGS_SCALE,    3)

DECLARE_SET(AnimationFlags, ANIMATION_FLAGS)

// typedef struct {
//     u8 animationFlags;
//     CardView *card;
//     float _start_width;
//     float _start_height;
//     Vec2 _start_position;
//
//     float width;
//     float height;
//     float scale;
//     Vec2 position;
//
//
//     float duration;    // total time in seconds
//     float elapsed;     // time passed
//     bool active;
//
// } CardAnimation;

typedef struct {
    //logic
    Entity player;
    Entity enemies[5];
    int enemy_count;
    int turn;
    u32 rng_seed;
    State state;

    //render
    // CardView hand[MAX_HAND_SIZE];
    // int hand_size;
    // int dragging_idx;
    // int selecting_idx;
    // Vec2 drag_offset;
    // CardAnimation animations[MAX_HAND_SIZE];
} GameState;

// typedef struct {
//     float width;
//     float height;
//     Vector2 position;
//     float duration;
//     float scale;
// } TransformParams;

/*#define PushTransform(gs, card, index, ...) \
    _PushTransform((gs), (card), (index), (TransformParams){ \
            .duration = 0.3 , \
            .width = -1, \
            .height = -1, \
            .position = {-1, -1}, \
            __VA_ARGS__  })
*/

// static inline void _PushTransform(GameState *gs, CardView *card, int index, TransformParams params)
// {
//     if (gs->animations[index].active) return;
//
//
//     CardAnimation animation = {
//         .card = card,
//         ._start_width = card->width,
//         ._start_height = card->height,
//         ._start_position = card->position,
//         .width = params.width,
//         .height = params.height,
//         .position = params.position,
//         .duration = params.duration,
//         .scale = params.scale,
//         .active = true,
//     };
//
//     if (params.width >= 0) animation.animationFlags |= ANIMATION_FLAGS_WIDTH;
//     if (params.height >= 0) animation.animationFlags |= ANIMATION_FLAGS_HEIGHT;
//     if (params.scale >= 0) animation.animationFlags |= ANIMATION_FLAGS_SCALE;
//     if (params.position.x >= 0 && params.position.y >= 0) animation.animationFlags |= ANIMATION_FLAGS_POSITION;
//
//     gs->animations[index] = animation;
//
// }

void drawCards(Entity* entity);
void playCard(GameState* gameState, int cardIndex, int targetId);
void endTurn(GameState* gameState);
void enemyTurn(GameState* gameState);
void applyCardEffect(GameState* gameState, Card* card, Entity* caster, int targetId);

void shuffleDeck(GameState *gs);
void initializePlayerDeckIronClad(Entity *player);
void initBattle(Entity* player);
void startSelecting(GameState *gs);
const char* bufTypeToString(BufType type);

// void begin_ui(UIState* state);
// void end_ui(UIState* state);
// u16 update_control(UIState* ui, u64 id, Rectangle rect, u8 allowed_buttons);



#endif
