#include <stdio.h>
#include "game.h"
#include "cards.h"
#include<assert.h>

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

void initializePlayerDeck(Entity *player)
{
    player->deckSize = 0;
    int strikes = 5;
    int defends = 4;
    // TODO bash

    for (int i = 0; i < strikes; ++i)
    {
        assert(player->deckSize < DECK_SIZE);
        player->deck[player->deckSize++] = &strikeCard;
    }

    for (int i = 0; i < defends; ++i)
    {
        assert(player->deckSize < DECK_SIZE);
        player->deck[player->deckSize++] = &defendCard;
    }
}

// assume the deck would be shuffled before this call
void drawCard(Entity* player)
{
    assert(player->deckSize > 0);
    Card *card = player->deck[--player->deckSize];

    assert(player->handSize < 10);
    player->hand[player->handSize++] = card;
}
