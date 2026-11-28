CC = gcc
CFLAGS = -g -O0 -Wall -Wextra
sudoku3: sudoku3.c

# Nix dev shell enables _FORTIFY_SOURCE, which warns at -O0; drop it for debug builds
export NIX_HARDENING_ENABLE := $(filter-out fortify fortify3,$(NIX_HARDENING_ENABLE))
