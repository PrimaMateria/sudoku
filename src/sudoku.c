#include "analyze.h"
#include "print.h"
#include "types.h"
#include "utils.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static unsigned long long iterations = 0;
static unsigned long long max_depth = 0;
static double average_root_gueess_time = 0;

void report(Board board, int depth, clock_t start_time,
            clock_t iteration_start_time) {
  // wait_keypress();
  if (depth > max_depth) {
    max_depth = depth;
  }

  clock_t now = clock();

  Stats stats;
  stats.iterations = iterations++;
  stats.depth = depth;
  stats.max_depth = max_depth;
  stats.elapsed_time = (double)(now - start_time) / CLOCKS_PER_SEC;
  stats.iteration_elapsed_time =
      (double)(now - iteration_start_time) / CLOCKS_PER_SEC;

  if (depth == 1) {
    if (average_root_gueess_time = 0) {
      average_root_gueess_time = stats.iteration_elapsed_time;
    } else {
      average_root_gueess_time =
          (average_root_gueess_time + stats.iteration_elapsed_time) / 2;
    }
  }
  stats.average_root_guess_time = average_root_gueess_time;

  print_ui(board, stats);
}

// return 1 - solved, 0 - not solved
int solve(Board board, int depth, clock_t start_time) {
  clock_t iteration_start_time = clock();
  int unsolved_count = 0;

  while (1) {
    analyze(board);

    if (is_invalid(board)) {
      printf("Invalid\n");
      break;
    }

    if (is_solved(board)) {
      printf("Solved\n");
      return 1;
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

          int status = solve(new_board, depth + 1, start_time);

          // escape out when solved
          if (status == 1) {
            return 1;
          }
        }
      }

      break;
    }

    report(board, depth, start_time, iteration_start_time);

    unsolved_count = new_unsolved_count;
  }

  return 0;
}

void prepare_board(int *input, Board board) {
  for (int i = 0; i < 9 * 9; i++) {
    board[i][0] = input[i];
  }
}

int main(void) {
  // clear screen
  printf("\033[2J");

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

  clock_t start_time = clock();
  solve(board, 0, start_time);

  return 0;
}
