#ifndef TESZT_H
#define TESZT_H

#include "beolvas.h"

int szokoev(int ev);
int honap_napok(int ev, int honap);
int datum_ell(int ev, int honap, int nap);
int ido_ell(int ora, int perc);
int idopont_kezdo_ell(int kezdo_ora, int kezdo_perc, int veg_ora, int veg_perc);
int datum_osszehasonlit(Adatok *datum1, Adatok *datum2);


#endif //TESZT_H
