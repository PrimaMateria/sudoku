#include <stdio.h>
#include <stdlib.h>

void print_board(int *board_start) {
  // top border
  printf("+-------+-------+-------+\n");

  for (int row = 0; row < 9; row++) {
    for (int column = 0; column < 9; column++) {
      // left border
      if (column == 0) {
        printf("| ");
      }

      // cell
      int cell_value = *(board_start + ((row * 9) + column));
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

void get_row(int *board_start, int *board_row_start, int row) {
  int index = 0;
  for (int i = 0; i < 9; i++) {
    int val = *(board_start + (row * 9 + i));
    if (val != 0) {
      *(board_row_start + (index++)) = val;
    }
  }
  // stopper
  *(board_row_start + (index++)) = 0;
}

void examine_board(int *board_start) {
  for (int row = 0; row < 9; row++) {
    for (int col = 0; col < 9; col++) {
      printf("[%i][%i]\n", row, col);
      int board_row[9];
      get_row(board_start, &board_row[0], row);

      printf("row %i: ", row);
      int i = 0;
      while (1 == 1) {
        int val = *(&board_row[0] + (i++));
        if (val == 0) {
          break;
        }
        printf("%i ", val);
      }

      printf("\n\n");
    }
  }
}

int main(void) {
  printf("sudoku\n");

  int board[81] = {9, 0, 0, 5, 0, 8, 0, 0, 7, 0, 8, 0, 3, 0, 2, 9, 0,
                   5, 0, 5, 4, 0, 0, 0, 0, 8, 0, 0, 7, 0, 6, 8, 0, 0,
                   3, 2, 1, 0, 0, 0, 0, 4, 0, 0, 8, 5, 0, 0, 2, 1, 9,
                   0, 6, 0, 0, 0, 0, 9, 0, 6, 0, 0, 1, 7, 2, 6, 0, 0,
                   1, 0, 4, 0, 0, 0, 1, 4, 7, 0, 0, 5, 6};

  print_board(&board[0]);
  examine_board(&board[0]);

  return 0;
}
