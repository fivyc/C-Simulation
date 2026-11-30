CC     = gcc
CFLAGS = -Wall -g -O2
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

src/game: src/main.c
	$(CC) $(CFLAGS) src/main.c -o src/game $(LDLIBS)

run: src/game
	./src/game

clean:
	rm -f src/game

WINCC = x86_64-w64-mingw32-gcc
RAYLIB_WIN = /mnt/c/raylib/w64devkit

windows: src/main.c
	$(WINCC) -O2 src/main.c -o Particle-simulation.exe -I$(RAYLIB_WIN)/include -L$(RAYLIB_WIN)/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static -mwindows