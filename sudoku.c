#include "print.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int row;
  int col;
} Coordinates;

int get_board_cell_index(Coordinates coordinates) {
  return (coordinates.row * 9) + coordinates.col;
}
int get_board_cell_value(int *board, int cell_index) {
  return (*(board + cell_index));
}

void find_region_options(int *board, int region_index,
                         Coordinates (*get_coordinates)(int, int),
                         int *region_options) {
  int option_index = 0;
  for (int option = 1; option <= 9; option++) {
    for (int region_cell_index = 0; region_cell_index < 9;
         region_cell_index++) {
      Coordinates coordinates =
          get_coordinates(region_index, region_cell_index);
      int board_cell_index = get_board_cell_index(coordinates);
      int board_cell_value = get_board_cell_value(board, board_cell_index);

      if (board_cell_value == option) {
        // this is not option, because it already exists in the region
        break;
      }

      if (region_cell_index == (9 - 1)) {
        region_options[option_index++] = option;
      }
    }
  }
}

void set_cell_options(int index, int *region_options, int **board_options) {
  int mem_size = 9 * sizeof(int);

  if (board_options[index] == NULL) {
    board_options[index] = malloc(mem_size);
    memcpy(board_options[index], region_options, mem_size);
  } else {

    int new_options_count = 0;
    int new_options[9] = {0};

    // intersection of old options and options of the current region
    for (int i = 0; i < 9; i++) {
      int region_option = region_options[i];

      if (region_option == 0) {
        // we hit the stopper, stop intersecting
        break;
      }

      // see if it existis in old options
      for (int j = 0; j < 9; j++) {
        int old_option = board_options[index][j];
        if (old_option == region_option) {
          new_options[new_options_count++] = region_option;
          break;
        }

        if (old_option == 0) {
          // we hit the end
          break;
        }
      }
    }

    memcpy(board_options[index], new_options, mem_size);
  }
}

void calculate_options(int *board, int **board_options,
                       Coordinates (*get_coordinates)(int, int)) {
  for (int region_index = 0; region_index < 9; region_index++) {
    int region_options[9] = {0};
    find_region_options(board, region_index, get_coordinates,
                        &region_options[0]);

    for (int region_cell_index = 0; region_cell_index < 9;
         region_cell_index++) {
      Coordinates coordinates =
          get_coordinates(region_index, region_cell_index);
      int index = get_board_cell_index(coordinates);
      int value = get_board_cell_value(board, index);

      if (value == 0) {
        set_cell_options(index, &region_options[0], board_options);
      }
    }
  }
}

void pin_unique_options(int *board, int **board_options,
                        Coordinates (*get_coordinates)(int, int)) {
  for (int region_index = 0; region_index < 9; region_index++) {
    for (int region_cell_index = 0; region_cell_index < 9;
         region_cell_index++) {
      Coordinates coordinates =
          get_coordinates(region_index, region_cell_index);
      int index = get_board_cell_index(coordinates);

      if (board_options[index] != NULL) {
        int *options = board_options[index];

        // if cell with options found, then for each option check other cells
        // with options. If the option is not found anywhere else, then this
        // option is pinned to the real board
        for (int option_index = 0;
             option_index < 9 && options[option_index] != 0; option_index++) {
          int option = options[option_index];

          int found = 0;
          for (int other_region_cell_index = 0; other_region_cell_index < 9;
               other_region_cell_index++) {

            // skip checking itself
            if (other_region_cell_index == region_cell_index) {
              continue;
            }

            Coordinates other_coordinates =
                get_coordinates(region_index, other_region_cell_index);
            int other_index = get_board_cell_index(other_coordinates);

            if (board_options[other_index] != NULL) {
              int *other_options = board_options[other_index];

              for (int other_option_index = 0;
                   other_option_index < 9 &&
                   other_options[other_option_index] != 0;
                   other_option_index++) {

                int other_option = other_options[other_option_index];
                if (other_option == option) {
                  found = 1;
                  goto done;
                }
              }
            }
          }

        done:
          if (found == 0) {
            *(board + index) = option;
          }
        }
      }
    }
  }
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

void reset_options(int **options) {
  for (int i = 0; i < 81; i++) {
    if (options[i] != NULL) {
      free(options[i]);
      options[i] = NULL;
    }
  }
}

int is_solved(int *board) {
  for (int i = 0; i < 9 * 9; i++) {
    if (*(board + i) == 0) {
      return 0;
    }
  }
  return 1;
}

int is_stuck(int unsolved_count, int new_unsolved_count) {
  return unsolved_count == new_unsolved_count;
}

int is_invalid(int **options) {
  for (int i = 0; i < 81; i++) {
    if (options[i] != NULL && options[i][0] == 0) {
      return 1;
    }
  }
  return 0;
}

int count_unsolved(int *board) {
  int count = 0;
  for (int i = 0; i < 9 * 9; i++) {
    if (*(board + i) == 0) {
      count++;
    }
  }
  return count;
}

void analyze(int *board, int **board_options) {
  calculate_options(board, board_options, get_row_coordinates);
  calculate_options(board, board_options, get_col_coordinates);
  calculate_options(board, board_options, get_quad_coordinates);
}

void pin(int *board, int **board_options) {
  pin_unique_options(board, board_options, get_row_coordinates);
  pin_unique_options(board, board_options, get_col_coordinates);
  pin_unique_options(board, board_options, get_quad_coordinates);
}

// somehow board options as input and then go for recursion
// mutates: board; board_options
// return: 0 = solved; 1 = invalid; 2 = stuck
int solve(int *board, int **options) {
  int unsolved_count = 0;

  while (1) {
    if (is_solved(board) == 1) {
      return 0;
    }

    if (is_invalid(options) == 1) {
      return 1;
    }

    analyze(board, options);
    pin(board, options);

    int new_unsolved_count = count_unsolved(board);
    if (is_stuck(new_unsolved_count, unsolved_count) == 1) {
      return 2;
    }

    unsolved_count = new_unsolved_count;
    reset_options(options);
  }
}

int main(void) {

  // int board[81] = {9, 0, 0, 5, 0, 8, 0, 0, 7, 0, 8, 0, 3, 0, 2, 9, 0,
  //                  5, 0, 5, 4, 0, 0, 0, 0, 8, 0, 0, 7, 0, 6, 8, 0, 0,
  //                  3, 2, 1, 0, 0, 0, 0, 4, 0, 0, 8, 5, 0, 0, 2, 1, 9,
  //                  0, 6, 0, 0, 0, 0, 9, 0, 6, 0, 0, 1, 7, 2, 6, 0, 0,
  //                  1, 0, 4, 0, 0, 0, 1, 4, 7, 0, 0, 5, 6};

  // Al Escargot
  int board[81] = {1, 0, 0, 0, 0, 7, 0, 9, 0, 0, 3, 0, 0, 2, 0, 0, 0,
                   8, 0, 0, 9, 6, 0, 0, 5, 0, 0, 0, 0, 5, 3, 0, 0, 9,
                   0, 0, 0, 1, 0, 0, 8, 0, 0, 0, 2, 6, 0, 0, 0, 0, 4,
                   0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 4, 0, 0, 0,
                   0, 0, 0, 7, 0, 0, 7, 0, 0, 0, 3, 0, 0};

  int *options[81] = {NULL};
  int state = solve(&board[0], options);
  print_board(board, options);

  switch (state) {
  case 0:
    printf("solved\n");
    break;
  case 1:
    printf("invalid\n");
    break;
  case 2:
    printf("stuck\n");
    break;
  default:
    printf("unexpected error\n");
    return 1;
  }

  return 0;
}
