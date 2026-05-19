#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "adatkezeles.h"
#include "beolvas.h"
#include "debugmalloc.h"
#include "teszt.h"



Adatok *esemeny_hozzaad(Adatok *eleje, Adatok *uj_adat) {
    Adatok *lemarado = NULL;
    Adatok *mozgo = eleje;

    while (mozgo != NULL && datum_osszehasonlit(mozgo,uj_adat)==-1) {
        lemarado = mozgo;
        mozgo = mozgo->kov;
    }

    /* beszúrás */
    if (lemarado == NULL) {
        uj_adat->kov = eleje;
        eleje = uj_adat;
    } else {
        lemarado->kov = uj_adat;
        uj_adat->kov = mozgo;
    }
    return eleje;
}


Adatok *elem_torlese(Adatok *lista) {
    int ev,honap, nap;
    printf("Add meg a torlendo datumot (eeee/hh/nn):");int kilepes = scanf("%d/%d/%d", &ev, &honap, &nap);
    if(kilepes==1 && ev==0) {
        printf("Kilepes a fomenube!\n");
        return NULL;
    }

    while(datum_ell(ev, honap, nap)!=1) {
        printf("Adj meg egy ervenyes datumot!\n");
        printf("Add meg a datumot (eeee/hh/nn):"); scanf("%d/%d/%d", &ev, &honap, &nap);
    }

    int kezdo_ora, kezdo_perc;
    printf("Add meg a torlendo esemeny kezdetenek idejet (oo:pp):"); scanf("%d:%d", &kezdo_ora, &kezdo_perc);

    while(ido_ell(kezdo_ora, kezdo_perc)!=1) {
        printf("Adj meg egy ervenyes datumot!\n");
        printf("Add meg az esemeny kezdetenek idejet (oo:pp):"); scanf("%d:%d", &kezdo_ora, &kezdo_perc);
    }

    int veg_ora, veg_perc;
    printf("Add meg a torlendo esemeny vegenek idejet (oo:pp):"); scanf("%d:%d", &veg_ora, &veg_perc);

    while(ido_ell(veg_ora, veg_perc)!=1  && idopont_kezdo_ell(kezdo_ora, kezdo_perc, veg_ora, veg_perc)!=1) {
        printf("Adj meg egy ervenyes datumot!\n");
        printf("Add meg az esemeny vegenek idejet (oo:pp):"); scanf("%d:%d", &veg_ora, &veg_perc);
    }

    char nev[51]; printf("Add meg a torlendo esemeny megnevezeset:"); scanf("%s", nev);

    Adatok *lemarado = NULL;
    Adatok *mozgo = lista;

    while (mozgo != NULL && (mozgo->ev != ev && mozgo->honap != honap && mozgo->nap != nap &&
        mozgo->kezdoora != kezdo_ora && mozgo->kezdoora != kezdo_perc && mozgo->vegora != veg_perc &&
        mozgo->vegperc != veg_perc && strcmp(mozgo->nev, nev) != 0)) {
        lemarado = mozgo;
        mozgo = mozgo->kov;
        }

    if(mozgo == NULL) {
        printf("A torles nem sikerult. Nem található ilyen esemény.\n");
    }

    else if(lemarado == NULL) {
        Adatok *ujelso = mozgo->kov;
        free(mozgo);
        lista = ujelso;
        printf("A torles sikeres volt.\n");
    }
    else {
        lemarado->kov = mozgo->kov;
        free(mozgo);
        printf("A torles sikeres volt.\n");
    }


    return lista;
}


Adatok *elem_modositasa(Adatok *lista) {
    printf("Add meg a modositando esemenyt!\n");
    Adatok *modositando = terminalbol_olvas();
    Adatok *lemarado = NULL;
    Adatok *mozgo = lista;

    while(mozgo != NULL && !(mozgo->ev == modositando->ev && mozgo->honap == modositando->honap && mozgo->nap == modositando->nap &&
    mozgo->kezdoora == modositando->kezdoora && mozgo->kezdoperc == modositando->kezdoperc &&
    mozgo->vegora == modositando->vegora && mozgo->vegperc == modositando->vegperc &&
    strcmp(mozgo->nev, modositando->nev)==0 && strcmp(mozgo->hely, modositando->hely)==0 && strcmp(mozgo->megj, modositando->megj)==0)) {
        lemarado = mozgo;
        mozgo = mozgo->kov;
    }

    if(mozgo == NULL) {
        printf("A modositas nem sikerult. Nincs ilyen elem.\n");
        free(modositando);
        return lista;
    }

    else if(lemarado == NULL) {
        Adatok *ujelso = mozgo->kov;
        free(mozgo);
        lista = ujelso;
    }
    else {
        lemarado->kov = mozgo->kov;
        free(mozgo);
    }


    printf("Add meg a modositott adatokat!");
    Adatok *modositott = terminalbol_olvas();
    lista = esemeny_hozzaad(lista, modositott);

    printf("A modositando elem torolve, uj elem hozzaadva.\n");

    free(modositando);
    return lista;
}


void listaz(Adatok *lista) {
    Adatok *mozgo;
    printf("Az esemenyeid:\n");
    for(mozgo=lista;mozgo!=NULL;mozgo=mozgo->kov) {
        printf("|%d/%d/%d|%d:%d|%d:%d|%s|%s|%s|\n", mozgo->ev, mozgo->honap, mozgo->nap, mozgo->kezdoora, mozgo->kezdoperc,
            mozgo->vegora, mozgo->vegperc, mozgo->nev, mozgo->hely, mozgo->megj);
    }
}
