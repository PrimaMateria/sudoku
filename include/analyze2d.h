#ifndef ANALYZE2D_H
#define ANALYZE2D_H

#include "types.h"

void analyze2d(Board board);

int is_solved2d(Board board);
int is_stuck2d(int unsolved_count, int new_unsolved_count);
int is_invalid2d(Board board);
int count_unsolved2d(Board board);

#endif
