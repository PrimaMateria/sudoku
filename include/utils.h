#ifndef UTILS_H
#define UTILS_H

#include "types.h"

int get_board_cell_index(Coordinates coordinates);
int get_board_cell_value(int *board, int cell_index);

int get_board_cell_value2d(Board board, int cell_index);

Coordinates get_row_coordinates(int row_index, int cell_index);
Coordinates get_col_coordinates(int col_index, int cell_index);
Coordinates get_quad_coordinates(int quad_index, int cell_index);

#endif
