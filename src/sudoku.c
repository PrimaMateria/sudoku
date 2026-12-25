#include "analyze.h"
#include "pin.h"
#include "print.h"
#include "types.h"
#include <stddef.h>
#include <stdio.h>
// guess
#include <string.h>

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

int guess(int *board, int **options) {

  // TODO: something is wrong here, the copy modifies the board. Also I need to
  // think to get rid of the two structures, keep only one board. I want to
  // ignore this guess branch, and refactor original solution.
  printf("guess start - board\n");
  print_board(board, options);
  int guessed_board[81] = {0};
  memcpy(board, guessed_board, sizeof(board));
  print_board(board, options);

  for (int field_index = 0; field_index < 9 * 9; field_index++) {
    int *field_options = options[field_index];
    if (field_options == NULL) {
      continue;
    }

    for (int field_option_index = 0; field_option_index < 9;
         field_option_index++) {
      int field_option = field_options[field_option_index];
      if (field_option == 0) {
        break;
      }

      int guessed_option = field_option;
      guessed_board[field_index] = guessed_option;

      int state = solve(guessed_board, options);

      printf("board\n");
      print_board(board, options);

      printf("guessed board\n");
      print_board(guessed_board, options);

      wait_keypress();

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
        break;
      default:
        printf("unexpected error\n");
        return 1;
      }
    }
  }
}

void prepare_board(int *input, Board board) {
  for (int i = 0; i < 9 * 9; i++) {
    board[i][0] = input[i];
  }
}

int main(void) {

  // easy
  int input[81] = {9, 0, 0, 5, 0, 8, 0, 0, 7, 0, 8, 0, 3, 0, 2, 9, 0,
                   5, 0, 5, 4, 0, 0, 0, 0, 8, 0, 0, 7, 0, 6, 8, 0, 0,
                   3, 2, 1, 0, 0, 0, 0, 4, 0, 0, 8, 5, 0, 0, 2, 1, 9,
                   0, 6, 0, 0, 0, 0, 9, 0, 6, 0, 0, 1, 7, 2, 6, 0, 0,
                   1, 0, 4, 0, 0, 0, 1, 4, 7, 0, 0, 5, 6};

  // Al Escargot
  // int board[81] = {1, 0, 0, 0, 0, 7, 0, 9, 0, 0, 3, 0, 0, 2, 0, 0, 0,
  //                  8, 0, 0, 9, 6, 0, 0, 5, 0, 0, 0, 0, 5, 3, 0, 0, 9,
  //                  0, 0, 0, 1, 0, 0, 8, 0, 0, 0, 2, 6, 0, 0, 0, 0, 4,
  //                  0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 4, 0, 0, 0,
  //                  0, 0, 0, 7, 0, 0, 7, 0, 0, 0, 3, 0, 0};
  Board board = {0};
  prepare_board(input, board);
  print_board2d(board);

  // while (1) {
  //   int state = solve(&board[0], options);
  //   print_board(board, options);

  //   switch (state) {
  //   case 0:
  //     printf("solved\n");
  //     return 0;
  //   case 1:
  //     printf("invalid\n");
  //     return 0;
  //   case 2:
  //     printf("stuck\n");
  //     return guess(board, options);
  //   default:
  //     printf("unexpected error\n");
  //     return 1;
  //   }
  // }

  return 0;
}
