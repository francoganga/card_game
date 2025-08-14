#ifndef GAME_H
#define GAME_H

#include "cards.h"
#include "common.h"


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
    int maxHp;
    int energy;
    int block;
    Card* hand[10];
    int handSize;
    Card* deck[MAX_DECK_SIZE];
    int deckSize;
    Card* discard[MAX_DECK_SIZE];
    int discardSize;
    Buf bufs[MAX_BUFS_SIZE];
    int bufsSize;
} Entity;

typedef struct {
    Entity player;
    Entity enemies[5];
    int enemyCount;
    int turn; // even: player, odd: enemy
    u32 rngSeed;
} GameState;

typedef struct {
    int draggingCardIndex;     // -1 if none
    float dragOffsetX, dragOffsetY;

    int hoveredCardIndex;      // -1 if none
    int hoveredEnemyIndex;     // for target preview

    float cardAnimations[10];  // animation progress for cards in hand
    float enemyShakeTimers[5]; // feedback effect
} UIState;

void drawCards(Entity* entity);
void playCard(GameState* gameState, int cardIndex, int targetId);
void endTurn(GameState* gameState);
void enemyTurn(GameState* gameState);
void applyCardEffect(GameState* gameState, Card* card, Entity* caster, int targetId);

void shuffleDeck(GameState *gs);
void initializePlayerDeckIronClad(Entity *player);
void initBattle(Entity* player);
const char* bufTypeToString(BufType type);

#endif
