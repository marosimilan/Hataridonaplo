#include <stdio.h>
#include <stdlib.h>

#include "fileba_ir.h"
#include "beolvas.h"
#include "debugmalloc.h"

void lista_felszabadit(Adatok *lista) {
    while (lista != NULL) {
        Adatok *kov = lista->kov;
        free(lista);
        lista = kov;
    }
}

void mentes(Adatok *lista) {
    Adatok *elozo = filebol_olvas("ment");

    FILE *bizt_ment = fopen("biztonsagi_mentes.txt", "w");

    while(elozo != NULL) {
        if(elozo->kov != NULL)
            fprintf(bizt_ment,"%d;%d;%d;%d;%d;%d;%d;%s;%s;%s\n", elozo->ev, elozo->honap, elozo->nap,
                    elozo->kezdoora, elozo->kezdoperc, elozo->vegora, elozo->vegperc,
                    elozo->nev, elozo->hely, elozo->megj);
        else
            fprintf(bizt_ment,"%d;%d;%d;%d;%d;%d;%d;%s;%s;%s", elozo->ev, elozo->honap, elozo->nap,
                    elozo->kezdoora, elozo->kezdoperc, elozo->vegora, elozo->vegperc,
                    elozo->nev, elozo->hely, elozo->megj);

        Adatok *kov_elem = elozo->kov;
        free(elozo);
        elozo = kov_elem;
    }
    fclose(bizt_ment);
    free(elozo);


    FILE *ment = fopen("hataridonaplo.txt", "w");
    Adatok *mentes;

    for(mentes=lista;mentes!=NULL;mentes=mentes->kov) {
        if(mentes->kov != NULL)
            fprintf(bizt_ment,"%d;%d;%d;%d;%d;%d;%d;%s;%s;%s\n", mentes->ev, mentes->honap, mentes->nap,
                    mentes->kezdoora, mentes->kezdoperc, mentes->vegora, mentes->vegperc,
                    mentes->nev, mentes->hely, mentes->megj);
        else
            fprintf(bizt_ment,"%d;%d;%d;%d;%d;%d;%d;%s;%s;%s", mentes->ev, mentes->honap, mentes->nap,
                    mentes->kezdoora, mentes->kezdoperc, mentes->vegora, mentes->vegperc,
                    mentes->nev, mentes->hely, mentes->megj);
    }
    printf("A mentes sikeres volt.\n");
    fclose(ment);
}

void visszaallit() {
    Adatok *adatok = filebol_olvas("visszaallit");
    FILE *ment = fopen("hataridonaplo.txt", "w");
    Adatok *mentes;

    for(mentes=adatok;mentes!=NULL;mentes=mentes->kov) {
        if(mentes->kov != NULL)
            fprintf(ment,"%d;%d;%d;%d;%d;%d;%d;%s;%s;%s\n", mentes->ev, mentes->honap, mentes->nap,
                    mentes->kezdoora, mentes->kezdoperc, mentes->vegora, mentes->vegperc,
                    mentes->nev, mentes->hely, mentes->megj);
        else
            fprintf(ment,"%d;%d;%d;%d;%d;%d;%d;%s;%s;%s", mentes->ev, mentes->honap, mentes->nap,
                    mentes->kezdoora, mentes->kezdoperc, mentes->vegora, mentes->vegperc,
                    mentes->nev, mentes->hely, mentes->megj);
    }
    printf("A visszaallitas sikeres volt.\n");
    fclose(ment);
}
