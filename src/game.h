#ifndef GAME_H
#define GAME_H

#include "cards.h"
#include "common.h"
#include "ui.h"
#include "raylib.h"
#include "renderer.h"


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

typedef struct {
    const char* name;
    int hp;
    int max_hp;
    int energy;
    int block;
    Card* hand[10];
    int hand_size;
    Card* deck[MAX_DECK_SIZE];
    int deck_size;
    Card* discard[MAX_DECK_SIZE];
    int discard_size;
    Buf bufs[MAX_BUFS_SIZE];
    int bufs_size;
} Entity;

typedef struct {
    Entity player;
    Entity enemies[5];
    int enemy_count;
    int turn;
    u32 rng_seed;
    UIState ui_state;
    RenderState render_state;
} GameState;

void drawCards(Entity* entity);
void playCard(GameState* gameState, int cardIndex, int targetId);
void endTurn(GameState* gameState);
void enemyTurn(GameState* gameState);
void applyCardEffect(GameState* gameState, Card* card, Entity* caster, int targetId);

void shuffleDeck(GameState *gs);
void initializePlayerDeckIronClad(Entity *player);
void initBattle(Entity* player);
const char* bufTypeToString(BufType type);
// void begin_ui(UIState* state);
// void end_ui(UIState* state);
// u16 update_control(UIState* ui, u64 id, Rectangle rect, u8 allowed_buttons);

#endif
