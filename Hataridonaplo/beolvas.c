#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "beolvas.h"
#include "teszt.h"
#include "adatkezeles.h"
#include "debugmalloc.h"



Adatok *filebol_olvas(char valaszt[12]){
    Adatok *elso = NULL;
    FILE *fptr = NULL;
    int index = 1;

    if(strcmp(valaszt,"ment")==0) {
        fptr = fopen("hataridonaplo.txt", "r"); /*file megniytasa*/
    }

    else if(strcmp(valaszt,"visszaallit")==0) {
        fptr = fopen("biztonsagi_mentes.txt", "r"); /*file megniytasa*/
    }


    if (fgetc(fptr) == EOF) { /*ha üres a file NULL pointert ad vissza*/
        fclose(fptr);
        return NULL;
    }

    rewind(fptr); /*olvasasi pozicio visszaallitasa a file elejere*/

    while (1) { /*adatok beolvasasa soronkent*/
        Adatok *adatok = (Adatok*)malloc(sizeof(Adatok));

        if(fscanf(fptr, "%d;%d;%d;%d;%d;%d;%d;%50[^;];%50[^;];%50[^\n]",
            &adatok->ev, &adatok->honap, &adatok->nap, &adatok->kezdoora, &adatok->kezdoperc, &adatok->vegora,
            &adatok->vegperc, adatok->nev, adatok->hely, adatok->megj) != 10) {
            free(adatok);
            if(feof(fptr)) {
                break;
            }

            else {
                printf("Hiba tortent a(z) %d. sor beolvasasakor.\n", index);
                break;
            }
        }

        elso = esemeny_hozzaad(elso, adatok);

        index+=1;
    }

    fclose(fptr);
    return elso;
}

Adatok *terminalbol_olvas() {
    int ev, honap, nap;

    printf("Add meg a datumot (eeee/hh/nn):"); int kilepes = scanf("%d/%d/%d", &ev, &honap, &nap);

    if(kilepes==1 && ev==0) {
        return NULL;
    }
    /*ervenyesseg teszt*/
    while(datum_ell(ev, honap, nap)!=1) {
        printf("Adj meg egy ervenyes datumot!\n");
        printf("Add meg a datumot (eeee/hh/nn):"); scanf("%d/%d/%d", &ev, &honap, &nap);
    }
    /*ervenyesseg teszt vege*/

    int kezdo_ora, kezdo_perc;
    printf("Add meg az esemeny kezdetenek idejet (oo:pp):"); scanf("%d:%d", &kezdo_ora, &kezdo_perc);
    /*ervenyesseg teszt*/
    while(ido_ell(kezdo_ora, kezdo_perc)!=1) {
        printf("Adj meg egy ervenyes datumot!\n");
        printf("Add meg az esemeny kezdetenek idejet (oo:pp):"); scanf("%d:%d", &kezdo_ora, &kezdo_perc);
    }
    /*ervenyesseg teszt vege*/

    int veg_ora, veg_perc;
    printf("Add meg az esemeny vegenek idejet (oo:pp):"); scanf("%d:%d", &veg_ora, &veg_perc);
    /*ervenyesseg teszt*/
    while(1) {
        if(ido_ell(veg_ora, veg_perc)==1 && idopont_kezdo_ell(kezdo_ora, kezdo_perc, veg_ora, veg_perc)==1) {
                break;
        }
        printf("Adj meg egy ervenyes datumot!\n");
        printf("Add meg az esemeny vegenek idejet (oo:pp):"); scanf("%d:%d", &veg_ora, &veg_perc);
    }
    /*ervenyesseg teszt vege*/

    char nev[51]; printf("\nAdd meg az esemeny megnevezeset:"); scanf("%s", nev);
    char hely[51]; printf("Add meg az esemeny helyet (opcionalis, nem kivant valasznal: -):"); scanf("%s", hely);
    char megjegyzes[51]; printf("Adj megjegyzest az esemenyhez (opcionalis, nem kivant valasznal: -):"); scanf("%s", megjegyzes);

    Adatok *uj_adat;
    uj_adat = (Adatok*)malloc(sizeof(Adatok));

    uj_adat->ev = ev;
    uj_adat->honap = honap;
    uj_adat->nap = nap;
    uj_adat->kezdoora = kezdo_ora;
    uj_adat->kezdoperc = kezdo_perc;
    uj_adat->vegora = veg_ora;
    uj_adat->vegperc = veg_perc;
    strcpy(uj_adat->hely, hely);
    strcpy(uj_adat->nev, nev);
    strcpy(uj_adat->megj, megjegyzes);

    return uj_adat;
}
    