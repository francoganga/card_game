#include "game.h"
#include <stdio.h>
#include <stdbool.h>



int main() {


    GameState gameState = {0};

    gameState.enemyCount = 1;
    gameState.player.hp = 100;
    gameState.player.energy = 1;
    gameState.rngSeed = 123456;

    gameState.enemyCount = 1;
    gameState.enemies[0].hp = 50;
    gameState.enemies[0].block = 0;


    initializePlayerDeckIronClad(&gameState.player);
    shuffleDeck(&gameState);


    initBattle(&gameState.player);
    drawCards(&gameState.player);




    Entity *e = &gameState.enemies[0];

    printf("antes de atacar: hp=%d\n", e->hp);

    for (int i = 0; i < gameState.player.handSize; ++i)
    {
        Card *card = gameState.player.hand[i];

        printf("card[%d]: %s\n", i, card->name);
    }

    playCard(&gameState, 6, 0);
    playCard(&gameState, 0, 0);


    printf("despues de atacar: hp=%d\n", e->hp);







    return 0;
}
