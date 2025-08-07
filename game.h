#ifndef GAME_H
#define GAME_H

#include "cards.h"
#include "common.h"


typedef struct {
    const char* name;
    int hp;
    int maxHp;
    int energy;
    int block;
    Card* hand[10];
    int handSize;
    Card* deck[DECK_SIZE];
    int deckSize;
    Card* discard[50];
    int discardSize;
} Entity;

typedef struct {
    Entity player;
    Entity enemies[5];
    int enemyCount;
    int turn; // even: player, odd: enemy
    u32 rngSeed;
} GameState;

void drawCard(Entity* entity);
void playCard(GameState* gameState, Entity* caster, int cardIndex, int targetId);
void endTurn(GameState* gameState);
void enemyTurn(GameState* gameState);
void applyCardEffect(GameState* gameState, Card* card, Entity* caster, int targetId);

void shuffleDeck(GameState *gs);
void initializePlayerDeck(Entity *player);

#endif
