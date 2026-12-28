#include "types.h"
#include "utils.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void free_guess_list(GuessListItem *head_item) {
  GuessListItem *next_item = head_item;
  GuessListItem *curr_item = NULL;

  while (1) {
    curr_item = next_item;
    if (curr_item == NULL) {
      break;
    }

    next_item = curr_item->next;
    free(curr_item);

    if (next_item == NULL) {
      break;
    }
  }
}

GuessListItem *create_naive_guess_list(Board board) {
  GuessListItem *head_item = NULL;

  for (int i = 0; i < 9 * 9; i++) {
    if (board[i][0] == 0) {
      fprintf(stderr, "Unexpected cell with no options\n");
      exit(1);
    }

    if (board[i][1] == 0) {
      continue;
    }

    GuessListItem *prev_item = NULL;

    for (int j = 0; j < 9; j++) {
      if (board[i][j] == 0) {
        break;
      }

      GuessListItem *item = malloc(sizeof(GuessListItem));
      if (item == NULL) {
        fprintf(stderr, "Unexpected GuessListItem malloc failure\n");
      }

      item->cell_index = i;
      item->option_index = j;

      if (prev_item != NULL) {
        prev_item->next = item;
      }

      prev_item = item;

      if (head_item == NULL) {
        head_item = item;
      }
    }
  }
  return head_item;
}
