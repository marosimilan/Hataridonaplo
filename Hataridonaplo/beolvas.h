#ifndef BEOLVAS_H
#define BEOLVAS_H

typedef struct Adatok {
    int ev;
    int honap;
    int nap;
    int kezdoora;
    int kezdoperc;
    int vegora;
    int vegperc;
    char hely[51];
    char nev[51];
    char megj[51];
    struct Adatok *kov;
} Adatok;

Adatok *filebol_olvas(char valaszt[12]);
Adatok *terminalbol_olvas();

#endif //BEOLVAS_H
