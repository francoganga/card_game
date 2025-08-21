#include "common.h"
#include "cards.h"
#include "game.h"
#include <stdio.h>
#include<assert.h>


static void applyDamage(Entity *target, int damage)
{
    int dmg = damage - target->block;
    if (dmg < 0) dmg = 0;

    target->hp -= dmg;

    target->block -= damage;
    if (target->block < 0) target->block = 0;
}

void attackEffect(void* state, int targetId)
{
    GameState* gs = (GameState*)state;

    Entity* target = &gs->enemies[targetId];

    int dmg = strikeCard.damage;
    int remainingBlock = target->block - dmg;
    int blocked = target->block - remainingBlock;

    dmg -= target->block;
    if (dmg < 0) dmg = 0;

    if (remainingBlock > 0) {
        target->block = remainingBlock;
    } else {
        target->block = 0;
    }

    target->hp -= dmg;

    if (target->hp < 0) target->hp = 0;
    printf("Strike hits enemy %d for %d (blocked: %d) damage!\n", targetId, blocked, strikeCard.damage);
}

Card strikeCard = { 
    .id = 0,
    .name = "Strike",
    .cost = 1,
    .damage = 6,
    .target = TARGET_ENEMY,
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


void bashEffect(void *state, int targetId)
{
    GameState* gs = (GameState*)state;

    assert(targetId < gs->enemy_count);

    Entity* target = &gs->enemies[targetId];

    assert(target->bufs_size < MAX_BUFS_SIZE);

    Buf buf = {
        .duration = 2,
        .type = BUF_VULNERABLE,
    };

    target->bufs[target->bufs_size++] = buf;
}

Card bashCard = {
    .id = 2,
    .name = "Bash",
    .cost = 2,
    .damage = 8,
    .block = 0,
    .target = TARGET_ENEMY,
    .effect = bashEffect,
};
