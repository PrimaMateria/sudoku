#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int rows[9][9];
} Board;

void print_board(Board *board) {
  // top border
  printf("+-------+-------+-------+\n");

  for (int row = 0; row < 9; row++) {
    for (int column = 0; column < 9; column++) {
      // left border
      if (column == 0) {
        printf("| ");
      }

      // cell
      int cell_value = board->rows[row][column];
      if (cell_value > 0) {
        printf("%d ", cell_value);
      } else {
        printf(". ");
      }

      // column separator or right border
      if ((column + 1) % 3 == 0) {
        printf("| ");
      }
    }
    printf("\n");

    // row separator or bottom border
    if ((row + 1) % 3 == 0) {
      printf("+-------+-------+-------+\n");
    }
  }
}

void examine_board(Board *board) {

  for (int column = 0; column < 9; column++) {
    printf("Column %i: ", column);

    for (int column_index = 0; column_index < 9; column_index++) {
      printf("%i ", board->rows[column_index][column]);
    }
    printf("\n");
  }

  printf("\n");

  for (int row = 0; row < 9; row++) {
    printf("row %i: ", row);

    for (int row_index = 0; row_index < 9; row_index++) {
      printf("%i ", board->rows[row][row_index]);
    }
    printf("\n");
  }

  printf("\n");

  for (int quadrant = 0; quadrant < 9; quadrant++) {
    printf("quadrant %i: ", quadrant);
    int offset_row = (quadrant % 3) * 3;
    int offset_col = (quadrant / 3) * 3;

    for (int quadrant_index = 0; quadrant_index < 9; quadrant_index++) {
      int row = quadrant_index / 3;
      int col = quadrant_index % 3;
      printf("%i ", board->rows[offset_row + row][offset_col + col]);
    }
    printf("\n");
  }
}

int main(void) {
  printf("sudoku\n");

  Board board = {{{9, 0, 0, 5, 0, 8, 0, 0, 7},
                  {0, 8, 0, 3, 0, 2, 9, 0, 5},
                  {0, 5, 4, 0, 0, 0, 0, 8, 0},
                  {0, 7, 0, 6, 8, 0, 0, 3, 2},
                  {1, 0, 0, 0, 0, 4, 0, 0, 8},
                  {5, 0, 0, 2, 1, 9, 0, 6, 0},
                  {0, 0, 0, 9, 0, 6, 0, 0, 1},
                  {7, 2, 6, 0, 0, 1, 0, 4, 0},
                  {0, 0, 1, 4, 7, 0, 0, 5, 6}}};

  print_board(&board);
  examine_board(&board);

  // TODO: expand board -> convert it to extended structure with rows, columns
  // and quadrants

  // TODO: simple approach -> iterate over zero cells and write all possible
  // values based on row, column and quadrant; if there is only one possible
  // value write it in the reduce step; again; if stuck then print stuck;

  // TODO: strided views -> honestly  fuck it I neeed cache locality. But I need
  // to operate over the board, and then do I need to examine it over and over?

  // TODO: i am not going to itereate over and over, why not just how hardcoded
  // mem offset for each view and just read directly the cells?

  return 0;
}
