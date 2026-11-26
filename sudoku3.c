#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void print_missing() {}

void get_missing(int *board_start, int row, int *missing) {
  int missing_count = 0;
  for (int probe = 0; probe < 9; probe++) {
    for (int i = 0; i < 9; i++) {
      if (*(board_start + (row * 9) + i) == probe) {
        // if found break loop without adding to missing
        break;
      }
      // reaching the end, not found, add to missing
      if (i == 8) {
        missing[missing_count++] = probe;
      }
    }
  }
}

void set_missing() {}

void iterate_rows(int *board_start, int **probes) {
  for (int row = 0; row < 9; row++) {
    int missing[9] = {0};
    get_missing(board_start, row, &missing[0]);

    // set the probes
    for (int i = 0; i < 9; i++) {
      int cell_index = (row * 9) + i;
      int cell_value = *(board_start + cell_index);

      if (cell_value == 0) {
        int mem_size = 9 * sizeof(int);
        probes[cell_index] = malloc(mem_size);
        memcpy(probes[cell_index], missing, mem_size);
      }
    }
  }
}

void print_probes(int **probes) {
  for (int i = 0; i < 81; i++) {
    if (probes[i] != NULL) {
      printf("probe at %i: ", i);
      for (int j = 0; j < 9; j++) {
        printf("%i ", probes[i][j]);
      }
      printf("\n");
    }
  }
}

void free_probes(int **probes) {
  for (int i = 0; i < 81; i++) {
    if (probes[i] != NULL) {
      free(probes[i]);
    }
  }
}

void examine_board(int *board_start) {
  int *probes[81] = {NULL};
  iterate_rows(board_start, probes);
  print_probes(probes);
  free_probes(probes);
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
