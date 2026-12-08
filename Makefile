CC = gcc
CFLAGS = -g -O0 -Wall -Wextra

SRC = sudoku.c print.c utils.c pin.c analyze.c
OBJ = $(SRC:.c=.o)

sudoku: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJ) sudoku

# Nix dev shell enables _FORTIFY_SOURCE, which warns at -O0; drop it for debug builds
export NIX_HARDENING_ENABLE := $(filter-out fortify fortify3,$(NIX_HARDENING_ENABLE))
