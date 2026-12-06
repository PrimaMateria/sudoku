#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int row;
  int col;
} Coordinates;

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

void reset_board_options(int **board_options) {
  for (int i = 0; i < 81; i++) {
    if (board_options[i] != NULL) {
      free(board_options[i]);
      board_options[i] = NULL;
    }
  }
}

int is_board_solved(int *board) {
  for (int i = 0; i < 9 * 9; i++) {
    if (*(board + i) == 0) {
      return 0;
    }
  }
  return 1;
}

int count_missing(int *board) {
  int missing_count = 0;
  for (int i = 0; i < 9 * 9; i++) {
    if (*(board + i) == 0) {
      missing_count++;
    }
  }
  return missing_count;
}

void solve_board(int *board) {

  int *board_options[81] = {NULL};
  printf("initial\n");
  print_board(board, board_options);

  int previous_missing_count = 0;
  int cycle = 0;
  while (is_board_solved(board) == 0) {
    cycle++;

    printf("Cycle %d\n", cycle);

    calculate_options(board, board_options, get_row_coordinates);
    calculate_options(board, board_options, get_col_coordinates);
    calculate_options(board, board_options, get_quad_coordinates);
    // printf("after calculate\n");
    // print_board(board, board_options);

    pin_unique_options(board, board_options, get_row_coordinates);
    pin_unique_options(board, board_options, get_col_coordinates);
    pin_unique_options(board, board_options, get_quad_coordinates);
    // printf("after pinning\n");
    print_board(board, board_options);

    reset_board_options(board_options);
    // printf("after free\n");
    // print_board(board, board_options);

    int missing_count = count_missing(board);
    if (previous_missing_count == missing_count) {
      printf("Stuck\n");
      break;
    }
    previous_missing_count = missing_count;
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

  solve_board(&board[0]);

  return 0;
}
