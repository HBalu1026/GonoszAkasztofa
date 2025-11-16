#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "filekezeles.h"

// int main() {
//     Node *head = NULL;
//     const char *filename = "szavak.txt";
//     int wordLen = 0;

//     do {
//         printf("Kérlek add meg a szó hosszát! (0 < hossz): ");
//         scanf("%d", &wordLen);  // Fontos: &wordLen
//     } while (wordLen <= 0);

//     loadWordsFromFile(&head, filename);

//     // Itt tetszőlegesen feldolgozhatod a listát, ha kell

//     freeList(head);
//     return 0;
// }

int main() {
    Node *head = NULL;

    const char *filename = "../szotar/magyar_ascii.txt";
    int wordLen = 0;

    do {
        printf("Kérlek add meg a szó hosszát! (0 < hossz): ");
        scanf("%d", &wordLen);
    } while (wordLen <= 0);

    loadWordsFromFile(&head, filename);

    printList(head);
    freeList(head);
    return 0;
}