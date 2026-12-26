#include "analyze.h"
#include "print.h"
#include "types.h"
#include "utils.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

void find_region_options2d(Board board, int region_index,
                           Coordinates (*get_coordinates)(int, int),
                           int *region_options) {
  int option_index = 0;
  for (int option = 1; option <= 9; option++) {
    for (int region_cell_index = 0; region_cell_index < 9;
         region_cell_index++) {
      Coordinates coordinates =
          get_coordinates(region_index, region_cell_index);
      int board_cell_index = get_board_cell_index(coordinates);

      // TODO: reoccuring pattern - checking if the option is single or not,
      // should go to util, get value on index has - this util not useful,
      // returns first without checking if single, maybe reuse and fix
      if (board[board_cell_index][1] == 0 &&
          board[board_cell_index][0] == option) {
        // this is not option, because it already exists in the region
        break;
      }

      if (region_cell_index == (9 - 1)) {
        region_options[option_index++] = option;
      }
    }
  }
}

void set_cell_options2d(Board board, int index, int *region_options) {
  // count how many old options are already set
  int old_options_count = 0;
  for (int i = 0; i < 9; i++) {
    if (board[index][i] == 0) {
      break;
    }
    old_options_count++;
  }

  // if no old options yet set on board, we just directly set the region
  // options, and exit
  if (old_options_count == 0) {
    memcpy(board[index], region_options, 9 * sizeof(int));
    return;
  }

  int new_options_count = 0;
  int new_options[9] = {0};

  // intersection of old options and options of the current region
  for (int i = 0; i < 9; i++) {
    int region_option = region_options[i];

    if (region_option == 0) {
      // we hit the stopper, stop intersecting
      break;
    }

    // see if it exists in old options
    for (int j = 0; j < 9; j++) {
      int old_option = board[index][j];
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

  memcpy(board[index], new_options, 9 * sizeof(int));
}

void calculate_options2d(Board board,
                         Coordinates (*get_coordinates)(int, int)) {
  for (int region_index = 0; region_index < 9; region_index++) {
    int region_options[9] = {0};
    find_region_options2d(board, region_index, get_coordinates,
                          &region_options[0]);

    for (int region_cell_index = 0; region_cell_index < 9;
         region_cell_index++) {
      Coordinates coordinates =
          get_coordinates(region_index, region_cell_index);
      int index = get_board_cell_index(coordinates);

      if (board[index][0] == 0 || board[index][1] > 0) {
        set_cell_options2d(board, index, &region_options[0]);
      }
    }
  }
}

void analyze2d(Board board) {
  calculate_options2d(board, get_row_coordinates);
  print_board2d(board, "after row");
  wait_keypress();

  calculate_options2d(board, get_col_coordinates);
  print_board2d(board, "after col");
  wait_keypress();

  calculate_options2d(board, get_quad_coordinates);
  print_board2d(board, "after quad");
  wait_keypress();
}

// return 1 - solved, 0 - unsolved
int is_solved2d(Board board) {
  for (int i = 0; i < 9 * 9; i++) {
    // if no options, or more than one option
    if (board[i][0] == 0 || board[i][1] > 0) {
      return 0;
    }
  }
  return 1;
}

// return 1 - stuck, 0 - not stuck
int is_stuck2d(int unsolved_count, int new_unsolved_count) {
  return unsolved_count == new_unsolved_count;
}

// return l - invalid, 0 - still valid
int is_invalid2d(Board board) {
  for (int i = 0; i < 81; i++) {
    // if no option then this board is unsolvable - assuming the initial
    // analysis is already passed and fist options found
    if (board[i][0] == 0) {
      return 1;
    }
  }
  return 0;
}

int count_unsolved2d(Board board) {
  int count = 0;
  for (int i = 0; i < 9 * 9; i++) {
    // count all fields that still have more than one option
    if (board[i][1] > 0) {
      count++;
    }
  }
  return count;
}
