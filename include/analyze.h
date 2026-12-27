#ifndef ANALYZE_H
#define ANALYZE_H

#include "types.h"

void analyze(Board board);

int is_solved(Board board);
int is_stuck(int unsolved_count, int new_unsolved_count);
int is_invalid(Board board);
int count_unsolved(Board board);

#endif
