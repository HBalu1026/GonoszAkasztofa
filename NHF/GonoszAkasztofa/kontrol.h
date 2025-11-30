#ifndef KONTROL_H
#define KONTROL_H

#include "lista.h"

/* Feldolgoz egy egykarakteres vezérlőparancsot tippelés közben.
 * Visszatérési értékek: 0 -> folytatás, 1 -> újrajátszás, 2 -> kilépés
 */
int kontrol_command(char cmd,
                    Node **head,
                    int wordLen,
                    char revealed[],
                    int *current_case,
                    int *wordGuessAttempts,
                    char available[],
                    char notavailable[]);

/* Betölt egy mentett játékot a megadott útvonalról. Siker esetén feltölti *head-et (allokált), *wordLen-et,
 * *revealed-et (allokált, a hívónak kell felszabadítania), *current_case-et, *wordGuessAttempts-et,
 * valamint az available és notavailable tömböket. Siker esetén 1-et, sikertelenség esetén 0-t ad vissza.
 */
int kontrol_load_game(const char *path, Node **head, int *wordLen, char **revealed, int *current_case, int *wordGuessAttempts, char available[], char notavailable[]);

#endif /* KONTROL_H */
