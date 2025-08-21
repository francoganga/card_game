main:
	gcc -g main.c game.c cards.c -lraylib -o build/game && ./build/game


test:
	gcc test.c game.c cards.c lib/unity/unity.c -lraylib 
