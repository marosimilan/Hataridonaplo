#include "teszt.h"
#include "beolvas.h"
#include "debugmalloc.h"



int szokoev(int ev) {
    if((ev%4==0 && ev%100!=0) || (ev%400==0))
        return 1;
    return 0;
}

int honap_napok(int ev, int honap) {
    if((honap%2==1 && honap<8) || (honap%2==0 && honap>=8)) {
        return 31;
    }

    if(honap==2) {
        if(szokoev(ev))
            return 29;
        else
            return 28;
    }

    return 30;
}

int datum_ell(int ev, int honap, int nap) {
    if(ev<1 || honap<1 || honap>12 || nap<1 || nap > honap_napok(ev,honap)) {
        return 0;
    }

    return 1;
}

int ido_ell(int ora, int perc) {
    if (ora<0 || ora>23 || perc<0 || perc>59)
        return 0;
    return 1;
}

int idopont_kezdo_ell(int kezdo_ora, int kezdo_perc, int veg_ora, int veg_perc) {
    if(ido_ell(kezdo_ora,kezdo_perc)==0 || ido_ell(veg_ora,veg_perc)==0)
        return 0;
    if((kezdo_ora>veg_ora) || (kezdo_ora==veg_ora && (kezdo_perc>veg_perc || kezdo_perc==veg_perc))){
        return 0;
    }
    return 1;
}

int valaszt(int keres_datum, int keres_kezdo, int keres_veg) {
    if((keres_datum==1 || keres_datum==0) && (keres_kezdo==1 || keres_kezdo==0) && (keres_veg==1 || keres_veg==0))
        return 1;

    return 0;
}

int datum_osszehasonlit(Adatok *datum1, Adatok *datum2) {
    /* Dátum összehasonlítása (év, hónap, nap)*/
    if (datum1->ev<datum2->ev)
        return -1;
    if (datum1->ev>datum2->ev)
        return 1;

    if (datum1->honap<datum2->honap)
        return -1;
    if (datum1->honap>datum2->honap)
        return 1;

    if (datum1->nap<datum2->nap)
        return -1;
    if (datum1->nap>datum2->nap)
        return 1;

    /* Ha a datumok megegyeznek, akkor kezdo ido alapjan hasonlit ossze*/
    if (datum1->kezdoora<datum2->kezdoora)
        return -1;
    if (datum1->kezdoora>datum2->kezdoora)
        return 1;

    if (datum1->kezdoperc<datum2->kezdoperc)
        return -1;
    if (datum1->kezdoperc>datum2->kezdoperc)
        return 1;

    /* Ha a datumok es a kezdo ido is megegyezik, akkor veg ido alapjan hasonlit ossze*/
    if (datum1->vegora<datum2->vegora)
        return -1;
    if (datum1->vegora>datum2->vegora)
        return 1;

    if (datum1->vegperc < datum2->vegperc)
        return -1;
    if (datum1->vegperc > datum2->vegperc)
        return 1;
    /* Ha minden azonos -> egyenlo*/
    return 0;
}