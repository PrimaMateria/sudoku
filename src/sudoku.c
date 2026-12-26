#include "analyze.h"
#include "analyze2d.h"
#include "pin.h"
#include "print.h"
#include "types.h"
#include "utils.h"
#include <stddef.h>
#include <stdio.h>
// guess
#include <string.h>

// int guess(int *board, int **options) {

//   // TODO: something is wrong here, the copy modifies the board. Also I need
//   to
//   // think to get rid of the two structures, keep only one board. I want to
//   // ignore this guess branch, and refactor original solution.
//   printf("guess start - board\n");
//   print_board(board, options);
//   int guessed_board[81] = {0};
//   memcpy(board, guessed_board, sizeof(board));
//   print_board(board, options);

//   for (int field_index = 0; field_index < 9 * 9; field_index++) {
//     int *field_options = options[field_index];
//     if (field_options == NULL) {
//       continue;
//     }

//     for (int field_option_index = 0; field_option_index < 9;
//          field_option_index++) {
//       int field_option = field_options[field_option_index];
//       if (field_option == 0) {
//         break;
//       }

//       int guessed_option = field_option;
//       guessed_board[field_index] = guessed_option;

//       int state = crunch(guessed_board, options);

//       printf("board\n");
//       print_board(board, options);

//       printf("guessed board\n");
//       print_board(guessed_board, options);

//       wait_keypress();

//       switch (state) {
//       case 0:
//         printf("solved\n");
//         return 0;
//         break;
//       case 1:
//         printf("invalid\n");
//         return 0;
//         break;
//       case 2:
//         printf("stuck\n");
//         printf("guess\n");
//         guess(board, options);
//         break;
//       default:
//         printf("unexpected error\n");
//         return 1;
//       }
//     }
//   }
//   return 0;
// }

void solve(Board board) {
  int unsolved_count = 0;

  while (1) {
    analyze2d(board);
    print_board2d(board, "analyze");

    if (is_solved2d(board)) {
      printf("Solved\n");
      break;
    }

    if (is_invalid2d(board)) {
      printf("Invalid\n");
      break;
    }

    int new_unsolved_count = count_unsolved2d(board);
    if (is_stuck2d(new_unsolved_count, unsolved_count) == 1) {
      printf("Stuck\n");
      break;
    }

    unsolved_count = new_unsolved_count;
    wait_keypress();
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
  print_board2d(board, "prepare");
  solve(board);

  return 0;
}
