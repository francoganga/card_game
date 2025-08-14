#include <stdio.h>
#include "game.h"
#include "cards.h"
#include<assert.h>

const char* bufTypeToString(BufType type)
{
    switch(type) {
        case BUF_VULNERABLE: return "BUF_VULNERABLE";
        case BUF_WEAK:       return "BUF_WEAK";
        case BUF_FRAIL:      return "BUF_FRAIL";
        case BUF_POISON:     return "BUF_POISON";
        case BUF_STRENGTH:   return "BUF_STRENGTH";
        case BUF_DEXTERITY:  return "BUF_DEXTERITY";
    }
}

u32 nextRandom(u32* seed) {
    uint32_t x = *seed;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *seed = x;
    return x;
}

void shuffleDeck(GameState *gs) {
    for (int i = gs->player.deckSize - 1; i > 0; i--) {
        int j = nextRandom(&gs->rngSeed) % (i + 1);
        Card* temp = gs->player.deck[i];
        gs->player.deck[i] = gs->player.deck[j];
        gs->player.deck[j] = temp;
    }
}

// initialize the discard pile with the deck contents,
// then the deck will stay static and use only the discard pile
// for gameplay deck stays read only
void initializePlayerDeckIronClad(Entity *player)
{
    player->deckSize = 0;
    int strikes = 5;
    int defends = 4;
    // TODO bash

    player->deck[player->deckSize++] = &bashCard;

    for (int i = 0; i < strikes; ++i)
    {
        assert(player->deckSize < MAX_DECK_SIZE);
        player->deck[player->deckSize++] = &strikeCard;
    }

    for (int i = 0; i < defends; ++i)
    {
        assert(player->deckSize < MAX_DECK_SIZE);
        player->deck[player->deckSize++] = &defendCard;
    }
}

void initBattle(Entity* player)
{
    for (int i = 0; i < player->deckSize; ++i)
    {
        player->discard[player->discardSize++] = player->deck[i];
    }

}

// assume the deck would be shuffled before this call
void drawCards(Entity* player)
{
    assert(player->discardSize > 0);

    int discardSize = player->discardSize;
    printf("drawCards discardSize=%d\n", discardSize);

    for (int i = 0; i < discardSize; ++i)
    {
        Card *card = player->discard[--player->discardSize];
        // printf("player->hand[%d] = %s\n", player->handSize, card->name);
        player->hand[player->handSize++] = card;
    }
}


void dealDamage(Entity *player, Entity *target, int baseDamage)
{

    int damage = baseDamage;

    // check strenght / debuffs
    for (int i = 0; i < target->bufsSize; ++i)
    {
        Buf buf = target->bufs[i];

        if (buf.type == BUF_VULNERABLE)
        {
            damage = damage * 150/100;
        }
    }

    printf("damage=%d\n", damage);

    int dmg = damage - target->block;
    if (dmg < 0) dmg = 0;

    printf("deal %d damage\n", dmg);
    target->hp -= dmg;

    target->block -= damage;
    if (target->block < 0) target->block = 0;
}

void playCard(GameState* gameState, int cardIndex, int targetId)
{
    assert(cardIndex < HAND_SIZE);

    Entity *player = &gameState->player;

    Card *card = player->hand[cardIndex];

    if (gameState->player.energy < card->cost) return;
    printf("playing card: %s\n", card->name);

    player->energy -= card->cost;

    Entity *target = &gameState->enemies[targetId];

    if (card->type == CARD_ATTACK)
    {
        dealDamage(player, target, card->damage);
    }

    if (card->effect) card->effect(gameState, targetId);
}

