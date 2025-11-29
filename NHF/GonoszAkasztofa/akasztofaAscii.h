#ifndef AKASZTOFAASCII_H
#define AKASZTOFAASCII_H

/* Kiírja az akasztófa n-edik állapotát.
   `n` értéke 1..N ahol N a fájlban található utolsó # számozás.
   Ha `n` nagyobb, mint az utolsó eset, kiírja: "Vesztettel".
*/
void print_akasztofa_case(int n);

/* Visszaadja hány #-sel jelölt eset található a fájlban. */
int get_akasztofa_max_case(void);

#endif
