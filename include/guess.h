#ifndef GUESS_H
#define GUESS_H

#include "types.h"

void free_guess_list(GuessListItem *head_item);
GuessListItem *create_naive_guess_list(Board board);

#endif
