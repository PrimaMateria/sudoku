#ifndef PRINT_H
#define PRINT_H

#include "types.h"

void wait_keypress();

void print_board(Board board, char *title);
void print_ui(Board board, Stats stats);

#endif
