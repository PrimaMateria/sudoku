#include "utils.h"
#include "types.h"

int get_board_cell_index(Coordinates coordinates) {
  return (coordinates.row * 9) + coordinates.col;
}
int get_board_cell_value(int *board, int cell_index) {
  return (*(board + cell_index));
}

int get_board_cell_value2d(Board board, int cell_index) {
  return board[cell_index][0];
}

Coordinates get_row_coordinates(int row_index, int cell_index) {
  int row = row_index;
  int col = cell_index;

  Coordinates c = {row, col};
  return c;
}

Coordinates get_col_coordinates(int col_index, int cell_index) {
  int row = cell_index;
  int col = col_index;

  Coordinates c = {row, col};
  return c;
}

Coordinates get_quad_coordinates(int quad_index, int cell_index) {
  int offset_row = quad_index / 3;
  int offset_col = quad_index % 3;

  int row = offset_row * 3 + cell_index / 3;
  int col = offset_col * 3 + cell_index % 3;

  Coordinates c = {row, col};
  return c;
}
