#include "print.h"
#include <stdio.h>

void print_h_border() {
  printf(
      "+----------------------------------------------+------------------------"
      "----------------------+----------------------------------------------"
      "+\n");
}

void print_board(int *board, int **board_options) {
  // top border
  print_h_border();

  for (int row = 0; row < 9; row++) {
    for (int column = 0; column < 9; column++) {
      // left border
      if (column == 0) {
        printf("| ");
      }

      // cell
      int cell_index = ((row * 9) + column);
      int cell_value = *(board + cell_index);
      printf("[%02d] ", cell_index);
      if (cell_value > 0) {
        printf("   (%d)    ", cell_value);
      } else {
        if (board_options[cell_index] == NULL) {
          // printf("    ?     ");
          printf("          ");
        } else {
          for (int option = 1; option <= 9; option++) {
            int found = 0;
            for (int i = 0; i < 9; i++) {
              if (board_options[cell_index][i] == option) {
                found = 1;
                break;
              }
            }
            if (found == 1) {
              printf("%d", option);

            } else {
              printf(" ");
            }
          }
          printf(" ");
        }
      }

      // column separator or right border
      if ((column + 1) % 3 == 0) {
        printf("| ");
      }
    }
    printf("\n");

    // row separator or bottom border
    if ((row + 1) % 3 == 0) {
      print_h_border();
    }
  }
}

void wait_keypress() {
  printf("Press ENTER to continue...");
  fflush(stdout);
  getchar();
}

void print_board2d(Board board, char *title) {
  printf("\n%s\n", title);
  // top border
  print_h_border();

  for (int row = 0; row < 9; row++) {
    for (int column = 0; column < 9; column++) {

      // left border
      if (column == 0) {
        printf("| ");
      }

      int cell_index = ((row * 9) + column);
      printf("[%02d] ", cell_index);

      if (board[cell_index][0] == 0) {
        // no single number, nor array of options - init state where options
        // might not have been yet calculated
        printf("          ");

      } else if (board[cell_index][0] > 0 && board[cell_index][1] == 0) {
        // single number - the chosen one
        printf("   (%d)    ", board[cell_index][0]);

      } else {
        // array of options, print them in such manner that each is shows in its
        // designated slot
        for (int option = 1; option <= 9; option++) {
          int found = 0;
          for (int i = 0; i < 9; i++) {
            if (board[cell_index][i] == option) {
              found = 1;
              break;
            }
          }
          if (found == 1) {
            printf("%d", option);

          } else {
            printf(" ");
          }
        }
        printf(" ");
      }

      // column separator or right border
      if ((column + 1) % 3 == 0) {
        printf("| ");
      }
    }
    printf("\n");

    // row separator or bottom border
    if ((row + 1) % 3 == 0) {
      print_h_border();
    }
  }
}
