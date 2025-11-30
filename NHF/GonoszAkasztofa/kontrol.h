#ifndef KONTROL_H
#define KONTROL_H

#include "lista.h"

/* Process a single-character control command during guessing.
 * Returns: 0 = continue game, 1 = restart requested, 2 = exit requested. */
int kontrol_command(char cmd,
                    Node **head,
                    int wordLen,
                    char revealed[],
                    int *current_case,
                    int *wordGuessAttempts,
                    char available[],
                    char notavailable[]);

/* Load a saved game from path. On success, fills *head (allocated), *wordLen,
 * *revealed (allocated, caller must free), *current_case, *wordGuessAttempts,
 * available and notavailable arrays. Returns 1 on success, 0 on failure. */
int kontrol_load_game(const char *path, Node **head, int *wordLen, char **revealed, int *current_case, int *wordGuessAttempts, char available[], char notavailable[]);

#endif /* KONTROL_H */
