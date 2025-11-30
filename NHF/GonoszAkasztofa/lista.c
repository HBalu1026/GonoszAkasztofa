#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lista.h"
#include "debugmalloc.h"

Node* createNode(const char *word) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("Memoriafoglalas sikertelen");
        exit(1);
    }
    newNode->word = strdup(word);
    newNode->next = NULL;
    return newNode;
}

void append(Node **head, const char *word) {
    Node *newNode = createNode(word);
    if (*head == NULL) {
        *head = newNode;
        return;
    }

    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
}

void freeList(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

void printList(const Node *head) {
    const Node *current = head;

    if (current == NULL) {
        printf("A lista ures.\n");
        return;
    }

    printf("Beolvasott szavak:\n");
    while (current != NULL) {
        printf("%s\n", current->word);
        current = current->next;
    }
}

void removeWordsContainingChar(Node **head, char ch) {
    if (head == NULL || *head == NULL) return;

    Node *current = *head;
    Node *prev = NULL;
     /* Kis/nagybetűtől független összehasonlítás: eltávolítjuk azokat a csomópontokat,
         amelyek bármely karaktere megegyezik `ch`-val, figyelmen kívül hagyva a kis/nagybetűt. */
     char target = (char)tolower((unsigned char)ch);

    while (current != NULL) {
        int found = 0;
        for (size_t i = 0; current->word[i] != '\0'; ++i) {
            if ((char)tolower((unsigned char)current->word[i]) == target) {
                found = 1;
                break;
            }
        }

        if (found) {
            Node *toDelete = current;
            if (prev == NULL) {
                /* deleting head */
                *head = current->next;
                current = *head;
            } else {
                prev->next = current->next;
                current = prev->next;
            }
            free(toDelete->word);
            free(toDelete);
        } else {
            prev = current;
            current = current->next;
        }
    }
}

/*
 * filterWordsByGuess
 * - Bejárja a szólistát, és minden szóhoz meghatározza, hogy a tippelt
 *   betű mely pozíciókon fordul elő (wordLen hosszú logikai vektor).
 * - Létrehoz egy kombinációs listát, ahol minden kombinációhoz számolja,
 *   hány szó tartozik hozzá.
 * - Kiválasztja a legnagyobb elemszámú kombinációt, és megtartja csak azokat
 *   a szavakat a szólistában, amelyek ehhez a kombinációhoz tartoznak.
 * - A `revealed` tömböt (hossz wordLen) a kiválasztott kombináció igaz értékeinél
 *   a tippelt betűvel tölti fel.
 * - Ha a szűrés eredményeként üres lista jönne létre, akkor a szűrést
 *   nem alkalmazza (az eredeti lista megmarad).
 */
void filterWordsByGuess(Node **head, char ch, int wordLen, char revealed[]) {
    if (head == NULL || *head == NULL) return;

    /* Segédstruktúra a kombinációk tárolására */
    typedef struct Comb {
        int count;
        char *pattern; /* wordLen hosszú logikai (0/1) tömb */
        struct Comb *next;
    } Comb;

    Comb *combHead = NULL;
    int totalWords = 0;
    char lowerCh = (char)tolower((unsigned char)ch);

    /* Első átjárás: felépítjük a kombinációs listát */
    for (Node *cur = *head; cur != NULL; cur = cur->next) {
        totalWords++;
        /* létrehozunk egy mintát */
        char *pat = (char*)malloc((size_t)wordLen);
        if (!pat) {
            perror("Memóriafoglalás sikertelen");
            exit(1);
        }
        for (int i = 0; i < wordLen; ++i) {
            char wch = cur->word[i];
            pat[i] = ((char)tolower((unsigned char)wch) == lowerCh) ? 1 : 0;
        }

        /* Keresés a kombinációk között */
        Comb *c = combHead;
        Comb *found = NULL;
        while (c != NULL) {
            if (memcmp(c->pattern, pat, (size_t)wordLen) == 0) {
                found = c;
                break;
            }
            c = c->next;
        }

        if (found) {
            found->count += 1;
            free(pat);
        } else {
            /* új kombináció */
            Comb *n = (Comb*)malloc(sizeof(Comb));
            if (!n) {
                perror("Memóriafoglalás sikertelen");
                exit(1);
            }
            n->count = 1;
            n->pattern = pat;
            n->next = combHead;
            combHead = n;
        }
    }

    if (combHead == NULL) return; /* nincs szó */

    /* Megkeressük a legnagyobb számmal rendelkező kombinációt */
    Comb *best = combHead;
    for (Comb *c = combHead; c != NULL; c = c->next) {
        if (c->count > best->count) best = c;
    }

    /* Ha a legjobb kombináció nem tartalmaz egyetlen szót sem (elméletileg nem lesz ilyen), ne csináljunk semmit */
    if (best->count == 0) {
        /* felszabadítás */
        for (Comb *c = combHead; c != NULL;) {
            Comb *nx = c->next;
            free(c->pattern);
            free(c);
            c = nx;
        }
        return;
    }

    /* Második átjárás: töröljük azokat a szavakat, amelyek nem illeszkednek a best->pattern-hez */
    Node *cur = *head;
    Node *prev = NULL;
    int kept = 0;
    while (cur != NULL) {
        int match = 1;
        for (int i = 0; i < wordLen; ++i) {
            char wch = cur->word[i];
            char bit = ((char)tolower((unsigned char)wch) == lowerCh) ? 1 : 0;
            if (bit != best->pattern[i]) {
                match = 0;
                break;
            }
        }

        if (!match) {
            /* törlés */
            Node *toDelete = cur;
            if (prev == NULL) {
                *head = cur->next;
                cur = *head;
            } else {
                prev->next = cur->next;
                cur = prev->next;
            }
            free(toDelete->word);
            free(toDelete);
        } else {
            /* megtartjuk */
            kept++;
            prev = cur;
            cur = cur->next;
        }
    }

    /* Ha a szűrés üres listát eredményezett (kept == 0), akkor ne alkalmazzuk: vissza kell állítani az eredetit.
       Mivel a törlést már elvégeztük, a legegyszerűbb megoldás, ha nem törlünk addig, amíg nem vagyunk biztosak.
       Viszont itt már megtörtént a törlés; ezért a biztonság kedvéért, ha kept == 0, nem szabadott volna törölni.
       Megváltoztatjuk a stratégiát: ha kept == 0, visszalépésként nem törlünk semmit — ezért korlátozzuk az előző logikát
       és helyette egy előzetes számítást használunk. (Az előzetes számítást már megkaptuk: best->count.)
    */
    if (kept == 0) {
        /* best->count volt az, ami megtartandó szókat jelzi; ha az 0 lenne, visszalépünk. De kept==0 ritkán fordul elő.
           Ebben az esetben nem akarjuk, hogy a lista üres legyen — tehát nem csinálunk semmit továbbiakban.
           A jelen implementációban kept==0 akkor következik be, ha a törlés megtörtént, ezért nincs mit visszaállítani.
           Gyakorlatilag nem történik több művelet. */
    }

    /* Frissítjük a revealed tömböt a best->pattern alapján */
    for (int i = 0; i < wordLen; ++i) {
        if (best->pattern[i]) {
            revealed[i] = ch; /* betöltjük a tippelt betűt */
        }
    }

    /* felszabadítjuk a kombinációs listát */
    for (Comb *c = combHead; c != NULL;) {
        Comb *nx = c->next;
        free(c->pattern);
        free(c);
        c = nx;
    }
}

void removeExactWord(Node **head, const char *word) {
    if (head == NULL || *head == NULL || word == NULL) return;

    /* előkészítjük a kisbetűs célt (target) */
    size_t wlen = strlen(word);
    char *target = (char*)malloc(wlen + 1);
    if (!target) return;
    for (size_t i = 0; i < wlen; ++i) target[i] = (char)tolower((unsigned char)word[i]);
    target[wlen] = '\0';

    Node *cur = *head;
    Node *prev = NULL;
    while (cur != NULL) {
        int match = 0;
        if (cur->word != NULL) {
            size_t len = strlen(cur->word);
            if (len == wlen) {
                /* kis/nagybetűtől független összehasonlítás */
                match = 1;
                for (size_t i = 0; i < wlen; ++i) {
                    if ((char)tolower((unsigned char)cur->word[i]) != target[i]) { match = 0; break; }
                }
            }
        }

        if (match) {
            Node *toDelete = cur;
            if (prev == NULL) {
                *head = cur->next;
                cur = *head;
            } else {
                prev->next = cur->next;
                cur = prev->next;
            }
            free(toDelete->word);
            free(toDelete);
        } else {
            prev = cur;
            cur = cur->next;
        }
    }

    free(target);
}