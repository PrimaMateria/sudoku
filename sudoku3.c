#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_board(int *board_start, int **probes) {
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
      int cell_value = *(board_start + cell_index);
      printf("[%02d] ", cell_index);
      if (cell_value > 0) {
        printf("   (%d)    ", cell_value);
      } else {
        if (probes[cell_index] == NULL) {
          printf("    ?     ");
        } else {
          for (int probe = 1; probe <= 9; probe++) {
            int found = 0;
            for (int i = 0; i < 9; i++) {
              if (probes[cell_index][i] == probe) {
                found = 1;
                break;
              }
            }
            if (found == 1) {
              printf("%d", probe);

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

void set_probe(int cell_index, int *missing, int **probes) {
  int mem_size = 9 * sizeof(int);
  if (probes[cell_index] == NULL) {
    probes[cell_index] = malloc(mem_size);
    memcpy(probes[cell_index], missing, mem_size);
  } else {
    int probes_size = 0;
    while (probes_size < 9 && probes[cell_index][probes_size] != 0) {
      probes_size++;
    }

    int missing_size = 0;
    while (missing_size < 9 && missing[missing_size] != 0) {
      missing_size++;
    }

    if (missing_size < probes_size) {
      memcpy(probes[cell_index], missing, mem_size);
    }
  }
}

void get_missing_from_row(int *board_start, int row, int *missing) {
  int missing_count = 0;
  for (int probe = 1; probe <= 9; probe++) {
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

void iterate_rows(int *board_start, int **probes) {
  for (int row = 0; row < 9; row++) {
    int missing[9] = {0};
    get_missing_from_row(board_start, row, &missing[0]);

    for (int i = 0; i < 9; i++) {
      int cell_index = (row * 9) + i;
      int cell_value = *(board_start + cell_index);

      if (cell_value == 0) {
        set_probe(cell_index, &missing[0], probes);
      }
    }
  }
}

void get_missing_from_col(int *board_start, int col, int *missing) {
  int missing_count = 0;
  for (int probe = 1; probe <= 9; probe++) {
    for (int i = 0; i < 9; i++) {
      if (*(board_start + (i * 9) + col) == probe) {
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

void iterate_cols(int *board_start, int **probes) {
  for (int col = 0; col < 9; col++) {
    int missing[9] = {0};
    get_missing_from_col(board_start, col, &missing[0]);

    for (int i = 0; i < 9; i++) {
      int cell_index = (i * 9) + col;
      int cell_value = *(board_start + cell_index);

      if (cell_value == 0) {
        set_probe(cell_index, &missing[0], probes);
      }
    }
  }
}

void get_missing_from_quad(int *board_start, int quad, int *missing) {
  int missing_count = 0;
  for (int probe = 1; probe <= 9; probe++) {
    for (int i = 0; i < 9; i++) {
      int offset_row = quad / 3;
      int offset_col = quad % 3;

      int row = offset_row * 3 + i / 3;
      int col = offset_col * 3 + i % 3;

      int cell_index = (row * 9) + col;

      if (*(board_start + cell_index) == probe) {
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

void iterate_quads(int *board_start, int **probes) {
  for (int quad = 0; quad < 9; quad++) {
    int missing[9] = {0};
    get_missing_from_quad(board_start, quad, &missing[0]);

    for (int i = 0; i < 9; i++) {
      int offset_row = quad / 3;
      int offset_col = quad % 3;

      int row = offset_row * 3 + i / 3;
      int col = offset_col * 3 + i % 3;

      int cell_index = (row * 9) + col;
      int cell_value = *(board_start + cell_index);

      if (cell_value == 0) {
        set_probe(cell_index, &missing[0], probes);
      }
    }
  }
}

void print_probes(int **probes) {
  for (int i = 0; i < 81; i++) {
    if (probes[i] != NULL) {
      printf("probe at %i: ", i);
      for (int j = 0; j < 9; j++) {
        int probe = probes[i][j];
        if (probe != 0) {
          printf("%i ", probe);
        }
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

  print_board(board_start, probes);
  printf("=== rows ===\n");
  iterate_rows(board_start, probes);
  print_board(board_start, probes);
  // print_probes(probes);
  printf("=== cols ===\n");
  iterate_cols(board_start, probes);
  print_board(board_start, probes);
  // print_probes(probes);
  printf("=== quadrants ===\n");
  iterate_quads(board_start, probes);
  // print_probes(probes);
  print_board(board_start, probes);

  free_probes(probes);
}

int main(void) {
  // TODO: refactor; function to translate row,col coordinates to cell index;
  // functions for all looks similar only differ how cells are walked, maybe
  // pass walker from outside to universal function
  // TODO: cols not working, probe at 2 reports 1, but the col has already 1 ->
  // I cannot just take the smaller missing, I need remove some
  // TODO: add more lookups, quantrant's sibling rows and cols

  printf("sudoku\n");

  int board[81] = {9, 0, 0, 5, 0, 8, 0, 0, 7, 0, 8, 0, 3, 0, 2, 9, 0,
                   5, 0, 5, 4, 0, 0, 0, 0, 8, 0, 0, 7, 0, 6, 8, 0, 0,
                   3, 2, 1, 0, 0, 0, 0, 4, 0, 0, 8, 5, 0, 0, 2, 1, 9,
                   0, 6, 0, 0, 0, 0, 9, 0, 6, 0, 0, 1, 7, 2, 6, 0, 0,
                   1, 0, 4, 0, 0, 0, 1, 4, 7, 0, 0, 5, 6};

  examine_board(&board[0]);

  return 0;
}
