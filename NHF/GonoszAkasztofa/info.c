#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "info.h"
#include "debugmalloc.h"

static void clear_console(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_info(void) {
    clear_console();
    /* Rövid információs szöveg; szükség szerint módosítható */
    printf("info\n");
    printf("---\n");
    printf("Aarancsok:\n"
           "(1) - Betolti az alap magyar szotarat\n"
           "(2) - Betolti az alap angol szotarat\n"
           "(3) - Betolti egy kivalasztott mentest\n"
           "(4) - Jatekallas mentese (a szotar mappaba ment)\n"
           "(5) - Jatek ujrainditasa\n"
           "(9) - Azonnal kilep a jatekbol\n\n"
           "Nyomj ENTER-t a visszatereshez...");
}