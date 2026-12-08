#include "utils.h"
#include "types.h"

int get_board_cell_index(Coordinates coordinates) {
  return (coordinates.row * 9) + coordinates.col;
}
int get_board_cell_value(int *board, int cell_index) {
  return (*(board + cell_index));
}
