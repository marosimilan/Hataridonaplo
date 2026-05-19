#include <stdio.h>

#include "filekezeles.h"
#include "debugmalloc.h"

void megnyitas() {
    FILE *hn;
    FILE *biztm;
    hn = fopen("hataridonaplo.txt","a+");
    biztm = fopen("biztonsagi_mentes.txt","a+");

    fclose(hn);
    fclose(biztm);
}