main:
	gcc -g main.c game.c cards.c -lraylib -o build/game && ./build/game
