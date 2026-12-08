#include "analyze.h"
#include "types.h"
#include "utils.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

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

void reset_options(int **options) {
  for (int i = 0; i < 81; i++) {
    if (options[i] != NULL) {
      free(options[i]);
      options[i] = NULL;
    }
  }
}
