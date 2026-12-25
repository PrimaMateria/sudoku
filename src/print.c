#include "print.h"
#include <stdio.h>

void print_board(int *board, int **board_options) {
  // top border
  printf(
      "+----------------------------------------------+------------------------"
      "----------------------+----------------------------------------------"
      "+\n");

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
      printf("+----------------------------------------------+-----------------"
             "-------"
             "----------------------+------------------------------------------"
             "----"
             "+\n");
    }
  }
}

void wait_keypress() {
  printf("Press ENTER to continue...");
  fflush(stdout);
  getchar();
}
