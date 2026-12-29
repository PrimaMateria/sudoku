#include "analyze.h"
#include "guess.h"
#include "print.h"
#include "types.h"
#include "utils.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static unsigned long long iterations = 0;
static unsigned long long max_depth = 0;
static double average_root_gueess_time = 0;
static int guesses = 0;

void report(Board board, int depth, clock_t start_time,
            clock_t iteration_start_time, int guesses) {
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
  stats.guesses = guesses;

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
      report(board, depth, start_time, iteration_start_time, guesses);
      break;
    }

    if (is_solved(board)) {
      printf("Solved\n");
      report(board, depth, start_time, iteration_start_time, guesses);
      return 1;
    }

    int new_unsolved_count = count_unsolved(board);
    if (is_stuck(new_unsolved_count, unsolved_count) == 1) {
      printf("Stuck\n");
      guesses++;
      report(board, depth, start_time, iteration_start_time, guesses);

      GuessListItem *head_item = create_naive_guess_list(board);
      GuessListItem *next_item = head_item;
      GuessListItem *curr_item = NULL;

      while (1) {
        curr_item = next_item;

        Board new_board = {0};
        memcpy(new_board, board, 9 * 9 * 9 * sizeof(int));

        assert(curr_item != NULL);
        assert(curr_item->cell_index >= 0);
        assert(curr_item->cell_index < 81);

        memset(new_board[curr_item->cell_index], 0, 9 * sizeof(int));
        new_board[curr_item->cell_index][0] =
            board[curr_item->cell_index][curr_item->option_index];

        int status = solve(new_board, depth + 1, start_time);

        // escape out when solved
        if (status == 1) {
          free_guess_list(head_item);
          return 1;
        }

        next_item = curr_item->next;

        if (next_item == NULL) {
          break;
        }
      }

      free_guess_list(head_item);
      break;
    }

    report(board, depth, start_time, iteration_start_time, guesses);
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
