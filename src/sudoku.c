#include "analyze.h"
#include "print.h"
#include "types.h"
#include "utils.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// return 1 - solved, 0 - not solved
int solve(Board board) {
  // print_board(board, "solve");
  // wait_keypress();

  int unsolved_count = 0;

  while (1) {
    analyze(board);
    print_board(board, "analyze");

    if (is_solved(board)) {
      printf("Solved\n");
      return 1;
    }

    // FIXME: now there are rows with duplicated numbers, I thought this can't
    // happen since there should not be an option even to force such value
    // there, I thought I will always rather stays with zero options. Where is
    // the mistake? I don't want to add this to the invalid detector, I want to
    // make sure this won't happen at all.
    if (is_invalid(board)) {
      printf("Invalid\n");
      break;
    }

    int new_unsolved_count = count_unsolved(board);
    if (is_stuck(new_unsolved_count, unsolved_count) == 1) {
      printf("Stuck\n");

      for (int i = 0; i < 9 * 9; i++) {
        if (board[i][0] == 0) {
          printf("Error - no option in the board\n");
          break;
        }

        if (board[i][1] == 0) {
          continue;
        }

        for (int j = 0; j < 9; j++) {
          if (board[i][j] == 0) {
            break;
          }

          Board new_board = {0};
          memcpy(new_board, board, 9 * 9 * 9 * sizeof(int));
          memset(new_board[i], 0, 9 * sizeof(int));
          new_board[i][0] = board[i][j];

          int status = solve(new_board);

          // escape out when solved
          if (status == 1) {
            return 1;
          }
        }

        printf("No sulution found\n");
      }

      break;
    }

    unsolved_count = new_unsolved_count;
    // ait_keypress();
  }

  return 0;
}

void prepare_board(int *input, Board board) {
  for (int i = 0; i < 9 * 9; i++) {
    board[i][0] = input[i];
  }
}

int main(void) {

  // easy
  // int input[81] = {9, 0, 0, 5, 0, 8, 0, 0, 7, 0, 8, 0, 3, 0, 2, 9, 0,
  //                  5, 0, 5, 4, 0, 0, 0, 0, 8, 0, 0, 7, 0, 6, 8, 0, 0,
  //                  3, 2, 1, 0, 0, 0, 0, 4, 0, 0, 8, 5, 0, 0, 2, 1, 9,
  //                  0, 6, 0, 0, 0, 0, 9, 0, 6, 0, 0, 1, 7, 2, 6, 0, 0,
  //                  1, 0, 4, 0, 0, 0, 1, 4, 7, 0, 0, 5, 6};

  // Al Escargot
  int input[81] = {1, 0, 0, 0, 0, 7, 0, 9, 0, 0, 3, 0, 0, 2, 0, 0, 0,
                   8, 0, 0, 9, 6, 0, 0, 5, 0, 0, 0, 0, 5, 3, 0, 0, 9,
                   0, 0, 0, 1, 0, 0, 8, 0, 0, 0, 2, 6, 0, 0, 0, 0, 4,
                   0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 4, 0, 0, 0,
                   0, 0, 0, 7, 0, 0, 7, 0, 0, 0, 3, 0, 0};
  Board board = {0};
  prepare_board(input, board);
  print_board(board, "prepare");
  solve(board);

  return 0;
}
