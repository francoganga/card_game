#include "game.h"
#include <stdio.h>



int main() {

    GameState gameState = {0};
    gameState.enemyCount = 1;
    gameState.player.hp = 100;
    gameState.rngSeed = 123456;
    gameState.enemyCount = 1;
    gameState.enemies[0].hp = 50;
    gameState.enemies[0].block = 5;


    initializePlayerDeck(&gameState.player);
    shuffleDeck(&gameState);

    strikeCard.effect(&gameState, 0)


    drawCard(&gameState.player);

    printf("block before defend = %d\n", gameState.player.block);

    defendCard.effect(&gameState, 0);
    printf("block after defend = %d\n", gameState.player.block);




    return 0;
}
