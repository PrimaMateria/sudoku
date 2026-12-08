#ifndef ANALYZE_H
#define ANALYZE_H

#include "types.h"

void calculate_options(int *board, int **board_options,
                       Coordinates (*get_coordinates)(int, int));
void reset_options(int **options);

#endif
