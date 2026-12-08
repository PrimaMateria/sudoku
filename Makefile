CC = gcc
CFLAGS = -g -O0 -Wall -Wextra -Iinclude

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))

sudoku: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -rf build sudoku

# Nix dev shell enables _FORTIFY_SOURCE, which warns at -O0; drop it for debug builds
export NIX_HARDENING_ENABLE := $(filter-out fortify fortify3,$(NIX_HARDENING_ENABLE))
