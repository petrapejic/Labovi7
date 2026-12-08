
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// cirkularne zdk a)

typedef struct Cvor {
    int podatak;
    struct Cvor* sljedeci;
} Cvor;

typedef struct {
    Cvor* vrh;
    int brojElemenata;
    int maksimalno;
} Stog;


void inicijalizacijaStoga(Stog* s, int max) {
    s->vrh = NULL;
    s->brojElemenata = 0;
    s->maksimalno = max;
}

void push(Stog* s) {
    if (s->brojElemenata == s->maksimalno) {
        printf("Stog je pun!\n");
        return;
    }

    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;

    if (s->vrh == NULL) {
        s->vrh = novi;
        novi->sljedeci = novi;
    }
    else {
        Cvor* zadnji = s->vrh;

        while (zadnji->sljedeci != s->vrh) {
            zadnji = zadnji->sljedeci;
        }

        novi->sljedeci = s->vrh;
        zadnji->sljedeci = novi;
        s->vrh = novi;
    }

    s->brojElemenata++;

    printf("Dodan element: %d\n", novi->podatak);
}

void pop(Stog* s) {
    if (s->vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* zaBrisanje = s->vrh;

    if (s->vrh->sljedeci == s->vrh) {
        s->vrh = NULL;
    }
    else {
        Cvor* zadnji = s->vrh;

        while (zadnji->sljedeci != s->vrh) {
            zadnji = zadnji->sljedeci;
        }

        s->vrh = s->vrh->sljedeci;
        zadnji->sljedeci = s->vrh;
    }

    printf("Uklonjen element: %d\n", zaBrisanje->podatak);

    free(zaBrisanje);
    s->brojElemenata--;
}

void ispisStoga(Stog* s) {
    if (s->vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* tekuci = s->vrh;

    printf("Elementi stoga: ");

    do {
        printf("%d ", tekuci->podatak);
        tekuci = tekuci->sljedeci;
    } while (tekuci != s->vrh);

    printf("\n");
}


void obrisiStog(Stog* s) {
    while (s->vrh != NULL) {
        Cvor* zaBrisanje = s->vrh;

        if (s->vrh->sljedeci == s->vrh) {
            s->vrh = NULL;
        }
        else {
            Cvor* zadnji = s->vrh;

            while (zadnji->sljedeci != s->vrh) {
                zadnji = zadnji->sljedeci;
            }

            s->vrh = s->vrh->sljedeci;
            zadnji->sljedeci = s->vrh;
        }

        free(zaBrisanje);
    }

    s->brojElemenata = 0;
}


// red s prioritetom zdk b)

typedef struct CvorPrioriteta {
    int podatak;
    int prioritet;
    struct CvorPrioriteta* sljedeci;
} CvorPrioriteta;

typedef struct {
    CvorPrioriteta* prvi;
} Red;

void inicijalizacijaReda(Red* r) {
    r->prvi = NULL;
}

void pushRed(Red* r) {
    CvorPrioriteta* novi =
        (CvorPrioriteta*)malloc(sizeof(CvorPrioriteta));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->prioritet = rand() % 5 + 1;
    novi->sljedeci = NULL;

    if (r->prvi == NULL ||
        novi->prioritet > r->prvi->prioritet) {

        novi->sljedeci = r->prvi;
        r->prvi = novi;
    }
    else {
        CvorPrioriteta* tekuci = r->prvi;

        while (tekuci->sljedeci != NULL &&
            tekuci->sljedeci->prioritet >= novi->prioritet) {

            tekuci = tekuci->sljedeci;
        }

        novi->sljedeci = tekuci->sljedeci;
        tekuci->sljedeci = novi;
    }

    printf("Dodan element: %d | Prioritet: %d\n",
        novi->podatak, novi->prioritet);
}

void popRed(Red* r) {
    if (r->prvi == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    CvorPrioriteta* zaBrisanje = r->prvi;

    printf("Uklonjen element: %d | Prioritet: %d\n",
        zaBrisanje->podatak, zaBrisanje->prioritet);

    r->prvi = r->prvi->sljedeci;

    free(zaBrisanje);
}

void ispisReda(Red* r) {
    if (r->prvi == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    CvorPrioriteta* tekuci = r->prvi;

    printf("Red od najveceg prioriteta:\n");

    while (tekuci != NULL) {
        printf("Podatak: %d | Prioritet: %d\n",
            tekuci->podatak, tekuci->prioritet);

        tekuci = tekuci->sljedeci;
    }
}

void obrisiRed(Red* r) {
    while (r->prvi != NULL) {
        CvorPrioriteta* zaBrisanje = r->prvi;
        r->prvi = r->prvi->sljedeci;
        free(zaBrisanje);
    }
}

int main() {
    srand((unsigned)time(NULL));

    int kapacitet;
    int izbor;

    Stog stog;
    Red red;

    printf("Unesite maksimalan broj elemenata stoga: ");
    scanf("%d", &kapacitet);

    if (kapacitet <= 0) {
        printf("Kapacitet mora biti pozitivan!\n");
        return 0;
    }

    inicijalizacijaStoga(&stog, kapacitet);
    inicijalizacijaReda(&red);

    do {
        printf("\n========== GLAVNI MENI ==========\n");
        printf("1. Cirkularni stog - PUSH\n");
        printf("2. Cirkularni stog - POP\n");
        printf("3. Ispis cirkularnog stoga\n");
        printf("4. Red s prioritetom - PUSH\n");
        printf("5. Red s prioritetom - POP\n");
        printf("6. Ispis reda s prioritetom\n");
        printf("0. Izlaz iz programa\n");

        printf("Izaberite opciju: ");
        scanf("%d", &izbor);

        switch (izbor) {
        case 1:
            push(&stog);
            break;

        case 2:
            pop(&stog);
            break;

        case 3:
            ispisStoga(&stog);
            break;

        case 4:
            pushRed(&red);
            break;

        case 5:
            popRed(&red);
            break;

        case 6:
            ispisReda(&red);
            break;

        case 0:
            printf("Kraj programa!\n");
            break;

        default:
            printf("Pogresan izbor!\n");
        }

    } while (izbor != 0);

    obrisiStog(&stog);
    obrisiRed(&red);

    return 0;
}
