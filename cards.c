#include "common.h"
#include "cards.h"
#include "game.h"
#include <stdio.h>

void attackEffect(void* state, int targetId)
{
    GameState* gs = (GameState*)state;

    Entity* target = &gs->enemies[targetId];

    target->block -= strikeCard.damage;

    target->hp -= strikeCard.damage;

    if (target->hp < 0) target->hp = 0;
    printf("Strike hits enemy %d for %d damage!\n", targetId, strikeCard.damage);
}

Card strikeCard = { 
    .id = 0,
    .name = "Strike",
    .cost = 1,
    .damage = 6,
    .target = TARGET_ENEMY,
    .effect = attackEffect,
};


void defendEffect(void *state, int targetId)
{
    GameState* gs = (GameState*)state;
    gs->player.block += defendCard.block;

    printf("Player used defend on self: gained %d defend\n", defendCard.block);
}

Card defendCard = {
    .id = 1,
    .name = "Defend",
    .cost = 1,
    .damage = 0,
    .block = 5,
    .target = TARGET_SELF,
    .effect = defendEffect,
};

