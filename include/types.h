#ifndef TYPES_H
#define TYPES_H

typedef struct {
  int row;
  int col;
} Coordinates;

typedef int Board[81][9];

typedef struct {
  int iterations;
  int depth;
  int max_depth;
  double elapsed_time;
  double iteration_elapsed_time;
  double average_root_guess_time;
  int guesses;
} Stats;

typedef struct GuessListItem {
  int cell_index;
  int option_index;
  struct GuessListItem *next;
} GuessListItem;

#endif
