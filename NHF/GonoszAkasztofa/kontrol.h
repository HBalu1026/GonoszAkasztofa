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

#endif /* KONTROL_H */
