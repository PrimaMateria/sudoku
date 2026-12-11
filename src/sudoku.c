#include "analyze.h"
#include "pin.h"
#include "print.h"
#include "types.h"
#include <stddef.h>
#include <stdio.h>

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

void guess(int *board, int **options) {
  for (int i = 0; i < 9 * 9; i++) {
    int *field_options = options[i];
    if (field_options != NULL) {
      // just take the first option now
      board[i] = field_options[0];
      break;
    }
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

  while (1) {
    int state = solve(&board[0], options);
    print_board(board, options);

    switch (state) {
    case 0:
      printf("solved\n");
      return 0;
      break;
    case 1:
      printf("invalid\n");
      return 0;
      break;
    case 2:
      printf("stuck\n");
      printf("guess\n");
      guess(board, options);
      print_board(board, options);
      break;
    default:
      printf("unexpected error\n");
      return 1;
    }
  }

  return 0;
}
