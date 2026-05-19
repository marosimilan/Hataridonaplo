#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#include "filekezeles.h"
#include "adatkezeles.h"
#include "fileba_ir.h"
#include "debugmalloc.h"
#include "keres.h"

void menupontok(void) {
    printf("||======================================||\n"
           "||[1] Uj esemeny hozzaadasa\t\t||\n"
           "||[2] Esemeny modositasa\t\t||\n"
           "||[3] Esemeny torlese\t\t\t||\n"
           "||[4] Esemenyek kilistazasa idorendben\t||\n"
           "||[5] Esemeny nev szerinti keresese\t||\n"
           "||[6] Adatbazis mentese\t\t\t||\n"
           "||[7] Adatbazis visszatoltese\t\t||\n"
           "||[-1] Kilepes\t\t\t\t||\n"
           "||======================================||\n");
}

int main(void) {
    int menu;
    megnyitas();
    menupontok();
    Adatok *kezel = filebol_olvas("ment");

    printf("Kerlek valassz egy menupontot:"); scanf("%d", &menu);
    while(menu != -1) {
        switch (menu) {
            /*esemeny hozzaadasa*/
            case 1:
                Adatok *terminal = terminalbol_olvas();
                if (terminal != NULL) {
                    kezel = esemeny_hozzaad(kezel, terminal);
                    printf("Esemeny hozzaadva.\n");
                }
                else printf("Kilepes a fomenube!\n");
                break;
            /*esemeny modositasa*/
            case 2:
                kezel = elem_modositasa(kezel);
                break;
            /*esemeny torlese*/
            case 3:
                kezel = elem_torlese(kezel);
                break;
            /*esemenyek kilistazasa*/
            case 4:
                listaz(kezel);
                break;
            /*esemeny nev szerinti*/
            case 5:
                keres(kezel);
                break;
            /*esemeny mentese*/
            case 6:
                mentes(kezel);
                break;
            /*esemeny visszatoltese*/
            case 7:
                visszaallit();
                lista_felszabadit(kezel);
                kezel = filebol_olvas("ment");
                break;

            default:
                printf("Ervenytelen valasz! Kerlek adj meg egy ujat!\n");
                break;
        }
        printf("\n");
        menupontok();
        printf("Kerlek valassz egy uj menupontot:"); scanf("%d", &menu);
        printf("\n");
    }

    printf("||================Kilepes================||\n");
    lista_felszabadit(kezel);

    return 0;
}