#ifndef TIPPELES_H
#define TIPPELES_H

typedef struct Node Node; // forward declaration

/* Visszatérési értékek:
	0 = normál kilépés (folytatás a main-ben)
	1 = új játék indítása
	2 = kilépés a programból
*/
/* New parameter: init_case and init_wordGuessAttempts allow restoring a saved game state. */
int guess_loop(Node **head, char available[], char notavailable[], int wordLen, char revealed[], int init_case, int init_wordGuessAttempts);

#endif
