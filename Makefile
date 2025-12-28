prog: *.c
	clear
	clang *.c -std=c99 -Ofast -lSDL -lSDL_image -lSDL_mixer -lSDL_ttf -lm -o prog
	./prog
	rm -fr prog *.o
