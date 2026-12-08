#ifndef PIN_H
#define PIN_H

#include "types.h"

void pin_unique_options(int *board, int **board_options,
                        Coordinates (*get_coordinates)(int, int));

#endif
