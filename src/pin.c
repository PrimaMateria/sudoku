#include "pin.h"
#include "types.h"
#include "utils.h"
#include <stddef.h>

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
