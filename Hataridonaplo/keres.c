#include <stdio.h>
#include <string.h>

#include "beolvas.h"
#include "keres.h"
#include "teszt.h"
#include "debugmalloc.h"

void keres(Adatok *lista) {
    char nev[51];
    int buff;
    printf("Add meg a keresett esemeny nevet: ");
    while ((buff = getchar()) != '\n' && buff != EOF);

    while(1) {
        if(fgets(nev, 51, stdin)!=NULL) {
            if(strcmp(nev,"0")) {
                printf("Kilepes a fomenube!\n");
                return;
            }

            if (nev[strlen(nev) - 1] != '\n') {
                printf("Ervenytelen valasz, kerlek probald meg ujra!\n"
                       "Add meg a keresett esemeny nevet: ");
            }
            else {
                if (strlen(nev) > 0 && nev[strlen(nev) - 1] == '\n') {
                    nev[strlen(nev) - 1] = '\0';
                }
                break;}
        }
        else {
            printf("Ervenytelen valasz, kerlek probald meg ujra!\n"
                       "Add meg a keresett esemeny nevet: ");
        }
        while ((buff = getchar()) != '\n' && buff != EOF);
    }

    char valaszt;

    printf("Szeretnel pontositani?(I/N) ");


    while(1) {          /*Igen, nem válasz tesztelése*/
        scanf("%c",&valaszt);
        while ((buff = getchar()) != '\n' && buff != EOF);
        if(valaszt == 'I' || valaszt == 'N') {
            break;
        }
        else {
            printf("Ervenytelen valasz, kerlek probald meg ujra!\n");
            printf("Szeretnel pontositani?(I/N) ");
        }
    }

    Adatok *mozgo;
    int letezik = 0;

    if(valaszt == 'N') { /*Nem válasz esetén az összes ilyen névvel rendelkező elem kiírása*/
        printf("A talalt elem(ek):\n");
        for(mozgo=lista;mozgo!=NULL;mozgo=mozgo->kov) {
            if(strcmp(nev,mozgo->nev)==0) {
                printf("|%d/%d/%d|%d:%d|%d:%d|%s|%s|%s|\n", mozgo->ev, mozgo->honap, mozgo->nap, mozgo->kezdoora, mozgo->kezdoperc,
                mozgo->vegora, mozgo->vegperc, mozgo->nev, mozgo->hely, mozgo->megj);

                if(letezik == 0)
                    letezik = 1;
            }
        }
        if(letezik == 0)
            printf("Nem letezik ilyen elem.\n");
    }

    else {
        int ev, honap, nap;

        printf("Add meg a keresesett datumot (eeee/hh/nn): ");
        while(1) {
            if(scanf("%d/%d/%d", &ev, &honap, &nap)==3 && datum_ell(ev, honap, nap)==1) {
                break;
            }
            printf("Ervenytelen valasz, probald ujra!\n"
                       "Add meg a keresesett datumot (eeee/hh/nn): ");
        }

        printf("\nA talalt elem(ek):\n");
        for(mozgo=lista;mozgo!=NULL;mozgo=mozgo->kov) {
            if(strcmp(nev,mozgo->nev)==0 && mozgo->ev==ev && mozgo->honap==honap && mozgo->nap==nap) {
                printf("|%d/%d/%d|%d:%d|%d:%d|%s|%s|%s|\n", mozgo->ev, mozgo->honap, mozgo->nap, mozgo->kezdoora, mozgo->kezdoperc,
                mozgo->vegora, mozgo->vegperc, mozgo->nev, mozgo->hely, mozgo->megj);

                letezik = 1;
            }
        }
        if(letezik == 0)
            printf("Nem letezik ilyen elem.\n");
    }

    printf("\nKereses vege!\n");
}

