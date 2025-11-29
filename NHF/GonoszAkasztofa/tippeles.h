#ifndef TIPPELES_H
#define TIPPELES_H

typedef struct Node Node; // forward declaration

/* Visszatérési értékek:
	0 = normál kilépés (folytatás a main-ben)
	1 = új játék indítása
	2 = kilépés a programból
*/
int guess_loop(Node **head, char available[], char notavailable[], int wordLen, char revealed[]);

#endif
