#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PILKARZY   20
#define MAX_DRUZYN     4
#define MAX_MECZY      6
#define MAX_W_DRUZYNIE 5
#define DL             30
#define DL_POWODU      80

typedef enum { TRAMPKARZ, JUNIOR, SENIOR } Kategoria;
typedef enum { ZAPLANOWANY, ROZEGRANY, ODWOLANY } StanMeczu;
typedef enum { WYGRANA, PRZEGRANA, REMIS } Wynik;

typedef struct {
    char imie[DL];
    char nazwisko[DL];
    int wiek;
    Kategoria kat;
    int aktywny;
    int druzyna;
} Pilkarz;

typedef struct {
    char nazwa[DL];
    Kategoria kat;
    int pilkarze[MAX_W_DRUZYNIE];
    int liczba;
} Druzyna;

typedef struct {
    int d1, d2;
    StanMeczu stan;
    union {
        struct { int gole1; int gole2; } wynik;
        char powod[DL_POWODU];
    } dane;
    Wynik rezultat;
} Mecz;

typedef struct {
    Kategoria kat;
    int mecze[MAX_MECZY];
    int liczba;
    int utworzona;
} Liga;

static const char *NAZWY_KAT[] = { "TRAMPKARZ", "JUNIOR", "SENIOR" };
static const char *NAZWY_STANU[] = { "ZAPLANOWANY", "ROZEGRANY", "ODWOLANY" };
static const char *NAZWY_WYNIKU[] = { "WYGRANA", "PRZEGRANA", "REMIS" };

static Pilkarz pilkarze[MAX_PILKARZY];
static Druzyna druzyny[MAX_DRUZYN];
static Mecz mecze[MAX_MECZY];
static Liga liga;
static int liczba_druzyn = 0;
static int liczba_meczy = 0;

static int wczytaj_liczbe(const char *komunikat, int min, int max)
{
    char bufor[64];
    int x;
    char reszta;

    for (;;) {
        printf("%s", komunikat);
        if (!fgets(bufor, sizeof bufor, stdin))
            exit(0);
        if (sscanf(bufor, "%d %c", &x, &reszta) == 1 && x >= min && x <= max)
            return x;
        printf("Podaj liczbe calkowita z zakresu %d..%d.\n", min, max);
    }
}

static void wczytaj_tekst(const char *komunikat, char *cel, size_t rozmiar)
{
    char bufor[256];
    size_t d;

    for (;;) {
        printf("%s", komunikat);
        if (!fgets(bufor, sizeof bufor, stdin))
            exit(0);
        d = strlen(bufor);
        if (d > 0 && bufor[d - 1] == '\n')
            bufor[--d] = '\0';
        if (d == 0) {
            printf("Tekst nie moze byc pusty.\n");
            continue;
        }
        if (d >= rozmiar) {
            printf("Tekst za dlugi (max %d znakow).\n", (int)rozmiar - 1);
            continue;
        }
        strcpy(cel, bufor);
        return;
    }
}

static Kategoria kategoria_z_wieku(int wiek)
{
    if (wiek <= 14) return TRAMPKARZ;
    if (wiek <= 18) return JUNIOR;
    return SENIOR;
}

static Wynik oblicz_wynik(int gole1, int gole2)
{
    if (gole1 > gole2) return WYGRANA;
    if (gole1 < gole2) return PRZEGRANA;
    return REMIS;
}

static int liczba_pilkarzy(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].aktywny) n++;
    return n;
}

static void wypisz_pilkarza(int i)
{
    printf("%2d. %s %s, wiek %d, %s", i + 1, pilkarze[i].imie, pilkarze[i].nazwisko,
           pilkarze[i].wiek, NAZWY_KAT[pilkarze[i].kat]);
    if (pilkarze[i].druzyna >= 0)
        printf(", druzyna: %s", druzyny[pilkarze[i].druzyna].nazwa);
    else
        printf(", bez druzyny");
    printf("\n");
}

static void wypisz_mecz(int i)
{
    Mecz *m = &mecze[i];

    printf("Mecz %d: %s vs %s [%s]", i + 1, druzyny[m->d1].nazwa, druzyny[m->d2].nazwa,
           NAZWY_STANU[m->stan]);
    if (m->stan == ROZEGRANY)
        printf(" wynik %d:%d (%s dla %s)", m->dane.wynik.gole1, m->dane.wynik.gole2,
               NAZWY_WYNIKU[m->rezultat], druzyny[m->d1].nazwa);
    else if (m->stan == ODWOLANY)
        printf(" powod: %s", m->dane.powod);
    printf("\n");
}

static int wybierz_druzyne(void)
{
    int i;

    if (liczba_druzyn == 0) {
        printf("Brak druzyn.\n");
        return -1;
    }
    for (i = 0; i < liczba_druzyn; i++)
        printf("%d. %s [%s] (%d/%d)\n", i + 1, druzyny[i].nazwa,
               NAZWY_KAT[druzyny[i].kat], druzyny[i].liczba, MAX_W_DRUZYNIE);
    return wczytaj_liczbe("Numer druzyny: ", 1, liczba_druzyn) - 1;
}

static int wybierz_mecz(void)
{
    int i;

    if (liczba_meczy == 0) {
        printf("Brak meczy.\n");
        return -1;
    }
    for (i = 0; i < liczba_meczy; i++)
        wypisz_mecz(i);
    return wczytaj_liczbe("Numer meczu: ", 1, liczba_meczy) - 1;
}

static int dodaj_pilkarza_dane(const char *imie, const char *nazwisko, int wiek)
{
    int i;
    Pilkarz *p;

    for (i = 0; i < MAX_PILKARZY; i++)
        if (!pilkarze[i].aktywny) break;
    if (i == MAX_PILKARZY)
        return -1;

    p = &pilkarze[i];
    strcpy(p->imie, imie);
    strcpy(p->nazwisko, nazwisko);
    p->wiek = wiek;
    p->kat = kategoria_z_wieku(wiek);
    p->druzyna = -1;
    p->aktywny = 1;
    return i;
}

static void dodaj_pilkarza(void)
{
    char imie[DL], nazwisko[DL];
    int wiek, id;

    if (liczba_pilkarzy() >= MAX_PILKARZY) {
        printf("Osiagnieto limit %d pilkarzy.\n", MAX_PILKARZY);
        return;
    }
    wczytaj_tekst("Imie: ", imie, DL);
    wczytaj_tekst("Nazwisko: ", nazwisko, DL);
    wiek = wczytaj_liczbe("Wiek (min. 10): ", 10, 99);
    id = dodaj_pilkarza_dane(imie, nazwisko, wiek);
    printf("Dodano pilkarza, kategoria: %s.\n", NAZWY_KAT[pilkarze[id].kat]);
}

static void lista_pilkarzy(void)
{
    int i, n = 0;
    for (i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].aktywny) {
            wypisz_pilkarza(i);
            n++;
        }
    if (n == 0)
        printf("Brak pilkarzy.\n");
}

static int wybierz_pilkarza(void)
{
    int id;

    if (liczba_pilkarzy() == 0) {
        printf("Brak pilkarzy.\n");
        return -1;
    }
    lista_pilkarzy();
    id = wczytaj_liczbe("Numer pilkarza: ", 1, MAX_PILKARZY) - 1;
    if (!pilkarze[id].aktywny) {
        printf("Nie ma pilkarza o takim numerze.\n");
        return -1;
    }
    return id;
}

static void edytuj_pilkarza(void)
{
    int id = wybierz_pilkarza();
    char imie[DL], nazwisko[DL];
    int wiek;
    Kategoria nowa_kat;
    Pilkarz *p;

    if (id < 0) return;
    p = &pilkarze[id];

    wczytaj_tekst("Nowe imie: ", imie, DL);
    wczytaj_tekst("Nowe nazwisko: ", nazwisko, DL);
    wiek = wczytaj_liczbe("Nowy wiek (min. 10): ", 10, 99);
    nowa_kat = kategoria_z_wieku(wiek);

    if (p->druzyna >= 0 && nowa_kat != druzyny[p->druzyna].kat) {
        printf("Nowy wiek zmienilby kategorie na %s, a druzyna jest w kategorii %s.\n"
               "Najpierw usun pilkarza z druzyny. Edycja anulowana.\n",
               NAZWY_KAT[nowa_kat], NAZWY_KAT[druzyny[p->druzyna].kat]);
        return;
    }
    strcpy(p->imie, imie);
    strcpy(p->nazwisko, nazwisko);
    p->wiek = wiek;
    p->kat = nowa_kat;
    printf("Zapisano zmiany, kategoria: %s.\n", NAZWY_KAT[p->kat]);
}

static void usun_pilkarza(void)
{
    int id = wybierz_pilkarza();

    if (id < 0) return;
    if (pilkarze[id].druzyna >= 0) {
        printf("Pilkarz jest w druzynie %s. Najpierw usun go z druzyny.\n",
               druzyny[pilkarze[id].druzyna].nazwa);
        return;
    }
    pilkarze[id].aktywny = 0;
    printf("Usunieto pilkarza.\n");
}

static int dodaj_druzyne_dane(const char *nazwa, Kategoria kat)
{
    Druzyna *d;

    if (liczba_druzyn >= MAX_DRUZYN)
        return -1;
    d = &druzyny[liczba_druzyn];
    strcpy(d->nazwa, nazwa);
    d->kat = kat;
    d->liczba = 0;
    return liczba_druzyn++;
}

static void dodaj_druzyne(void)
{
    char nazwa[DL];
    int k;

    if (liczba_druzyn >= MAX_DRUZYN) {
        printf("Osiagnieto limit %d druzyn.\n", MAX_DRUZYN);
        return;
    }
    wczytaj_tekst("Nazwa druzyny: ", nazwa, DL);
    printf("Kategoria: 1 - TRAMPKARZ (10-14), 2 - JUNIOR (15-18), 3 - SENIOR (19+)\n");
    k = wczytaj_liczbe("Wybor: ", 1, 3) - 1;
    dodaj_druzyne_dane(nazwa, (Kategoria)k);
    printf("Dodano druzyne %s [%s].\n", nazwa, NAZWY_KAT[k]);
}

static void przypisz(int p, int d)
{
    druzyny[d].pilkarze[druzyny[d].liczba++] = p;
    pilkarze[p].druzyna = d;
}

static void dodaj_do_druzyny(void)
{
    int d, p;

    d = wybierz_druzyne();
    if (d < 0) return;
    if (druzyny[d].liczba >= MAX_W_DRUZYNIE) {
        printf("Druzyna ma juz maksymalnie %d pilkarzy.\n", MAX_W_DRUZYNIE);
        return;
    }
    p = wybierz_pilkarza();
    if (p < 0) return;
    if (pilkarze[p].druzyna >= 0) {
        printf("Ten pilkarz jest juz w druzynie %s.\n", druzyny[pilkarze[p].druzyna].nazwa);
        return;
    }
    if (pilkarze[p].kat != druzyny[d].kat) {
        printf("Kategoria pilkarza (%s) nie zgadza sie z kategoria druzyny (%s).\n",
               NAZWY_KAT[pilkarze[p].kat], NAZWY_KAT[druzyny[d].kat]);
        return;
    }
    przypisz(p, d);
    printf("Dodano pilkarza do druzyny.\n");
}

static void usun_z_druzyny(void)
{
    int d, i, nr, p;

    d = wybierz_druzyne();
    if (d < 0) return;
    if (druzyny[d].liczba == 0) {
        printf("Druzyna jest pusta.\n");
        return;
    }
    for (i = 0; i < druzyny[d].liczba; i++) {
        p = druzyny[d].pilkarze[i];
        printf("%d. %s %s\n", i + 1, pilkarze[p].imie, pilkarze[p].nazwisko);
    }
    nr = wczytaj_liczbe("Numer pilkarza do usuniecia z druzyny: ", 1, druzyny[d].liczba) - 1;
    p = druzyny[d].pilkarze[nr];
    for (i = nr; i < druzyny[d].liczba - 1; i++)
        druzyny[d].pilkarze[i] = druzyny[d].pilkarze[i + 1];
    druzyny[d].liczba--;
    pilkarze[p].druzyna = -1;
    printf("Usunieto pilkarza z druzyny.\n");
}

static void lista_druzyn(void)
{
    int i, j, p;

    if (liczba_druzyn == 0) {
        printf("Brak druzyn.\n");
        return;
    }
    for (i = 0; i < liczba_druzyn; i++) {
        printf("%d. %s [%s], pilkarzy: %d/%d\n", i + 1, druzyny[i].nazwa,
               NAZWY_KAT[druzyny[i].kat], druzyny[i].liczba, MAX_W_DRUZYNIE);
        for (j = 0; j < druzyny[i].liczba; j++) {
            p = druzyny[i].pilkarze[j];
            printf("     - %s %s (%d lat)\n", pilkarze[p].imie, pilkarze[p].nazwisko,
                   pilkarze[p].wiek);
        }
    }
}

static int dodaj_mecz_dane(int d1, int d2)
{
    Mecz *m = &mecze[liczba_meczy];

    memset(m, 0, sizeof *m);
    m->d1 = d1;
    m->d2 = d2;
    m->stan = ZAPLANOWANY;
    return liczba_meczy++;
}

static void utworz_mecz(void)
{
    int d1, d2;

    if (liczba_meczy >= MAX_MECZY) {
        printf("Osiagnieto limit %d meczy.\n", MAX_MECZY);
        return;
    }
    if (liczba_druzyn < 2) {
        printf("Potrzebne sa co najmniej 2 druzyny.\n");
        return;
    }
    printf("Pierwsza druzyna:\n");
    d1 = wybierz_druzyne();
    printf("Druga druzyna:\n");
    d2 = wybierz_druzyne();
    if (d1 == d2) {
        printf("Druzyny musza byc rozne.\n");
        return;
    }
    dodaj_mecz_dane(d1, d2);
    printf("Utworzono mecz.\n");
}

static void wpisz_wynik(void)
{
    int id = wybierz_mecz();
    int g1, g2;
    Mecz *m;

    if (id < 0) return;
    m = &mecze[id];
    if (m->stan != ZAPLANOWANY) {
        printf("Ten mecz ma juz ustalony stan koncowy (%s).\n", NAZWY_STANU[m->stan]);
        return;
    }
    g1 = wczytaj_liczbe("Gole druzyny 1: ", 0, 99);
    g2 = wczytaj_liczbe("Gole druzyny 2: ", 0, 99);
    m->stan = ROZEGRANY;
    m->dane.wynik.gole1 = g1;
    m->dane.wynik.gole2 = g2;
    m->rezultat = oblicz_wynik(g1, g2);
    printf("Zapisano wynik. Rezultat dla %s: %s.\n", druzyny[m->d1].nazwa,
           NAZWY_WYNIKU[m->rezultat]);
}

static void odwolaj_mecz(void)
{
    int id = wybierz_mecz();
    Mecz *m;

    if (id < 0) return;
    m = &mecze[id];
    if (m->stan != ZAPLANOWANY) {
        printf("Ten mecz ma juz ustalony stan koncowy (%s).\n", NAZWY_STANU[m->stan]);
        return;
    }
    m->stan = ODWOLANY;
    wczytaj_tekst("Powod odwolania: ", m->dane.powod, DL_POWODU);
    printf("Mecz odwolany.\n");
}

static int znajdz_mecz(int a, int b)
{
    int i;
    for (i = 0; i < liczba_meczy; i++)
        if ((mecze[i].d1 == a && mecze[i].d2 == b) ||
            (mecze[i].d1 == b && mecze[i].d2 == a))
            return i;
    return -1;
}

static void utworz_lige(void)
{
    int k, i, j, n = 0, brakujace = 0, idx;
    int ids[MAX_DRUZYN];

    if (liga.utworzona) {
        printf("Liga zostala juz utworzona.\n");
        return;
    }
    printf("Kategoria ligi: 1 - TRAMPKARZ, 2 - JUNIOR, 3 - SENIOR\n");
    k = wczytaj_liczbe("Wybor: ", 1, 3) - 1;

    for (i = 0; i < liczba_druzyn; i++)
        if (druzyny[i].kat == (Kategoria)k)
            ids[n++] = i;
    if (n < 2) {
        printf("W kategorii %s sa tylko %d druzyny - potrzeba co najmniej 2.\n",
               NAZWY_KAT[k], n);
        return;
    }

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (znajdz_mecz(ids[i], ids[j]) < 0)
                brakujace++;
    if (liczba_meczy + brakujace > MAX_MECZY) {
        printf("Brak miejsca na mecze ligi (limit %d meczy).\n", MAX_MECZY);
        return;
    }

    liga.kat = (Kategoria)k;
    liga.liczba = 0;
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++) {
            idx = znajdz_mecz(ids[i], ids[j]);
            if (idx < 0)
                idx = dodaj_mecz_dane(ids[i], ids[j]);
            liga.mecze[liga.liczba++] = idx;
        }

    for (i = liga.liczba - 1; i > 0; i--) {
        int r = rand() % (i + 1);
        int tmp = liga.mecze[i];
        liga.mecze[i] = liga.mecze[r];
        liga.mecze[r] = tmp;
    }
    liga.utworzona = 1;
    printf("Utworzono lige %s: %d druzyn, %d meczy.\n", NAZWY_KAT[k], n, liga.liczba);
}

static void terminarz(void)
{
    int i;

    if (!liga.utworzona) {
        printf("Liga nie zostala jeszcze utworzona.\n");
        return;
    }
    printf("=== LIGA %s - terminarz i wyniki ===\n", NAZWY_KAT[liga.kat]);
    for (i = 0; i < liga.liczba; i++) {
        printf("%d) ", i + 1);
        wypisz_mecz(liga.mecze[i]);
    }
}

static void dane_przykladowe(void)
{
    static const char *nazwy[4] = { "Orly", "Lwy", "Wilki", "Sokoly" };
    static const char *imiona[8] = { "Adam", "Bartek", "Czarek", "Darek",
                                     "Ernest", "Filip", "Grzegorz", "Hubert" };
    static const char *nazwiska[8] = { "Kowalski", "Nowak", "Wisniewski", "Wojcik",
                                       "Kaminski", "Lewandowski", "Zielinski", "Szymanski" };
    int i, d, p;

    if (liczba_pilkarzy() != 0 || liczba_druzyn != 0 || liczba_meczy != 0) {
        printf("Dane przykladowe mozna wczytac tylko do pustego systemu.\n");
        return;
    }
    for (i = 0; i < 4; i++)
        dodaj_druzyne_dane(nazwy[i], SENIOR);
    for (i = 0; i < 8; i++) {
        p = dodaj_pilkarza_dane(imiona[i], nazwiska[i], 20 + i);
        d = i / 2;
        przypisz(p, d);
    }
    printf("Wczytano 4 druzyny SENIOR po 2 pilkarzy. Mozesz utworzyc lige (opcja 12).\n");
}

int main(void)
{
    int opcja;

    srand((unsigned)time(NULL));
    memset(&liga, 0, sizeof liga);

    do {
        printf("\n=== EWIDENCJA LIGI PILKARSKIEJ ===\n");
        printf(" 1. Dodaj pilkarza\n");
        printf(" 2. Edytuj pilkarza\n");
        printf(" 3. Usun pilkarza\n");
        printf(" 4. Lista pilkarzy\n");
        printf(" 5. Dodaj druzyne\n");
        printf(" 6. Dodaj pilkarza do druzyny\n");
        printf(" 7. Usun pilkarza z druzyny\n");
        printf(" 8. Lista druzyn\n");
        printf(" 9. Utworz mecz\n");
        printf("10. Wpisz wynik meczu\n");
        printf("11. Odwolaj mecz\n");
        printf("12. Utworz lige\n");
        printf("13. Terminarz i wyniki ligi\n");
        printf("14. Wczytaj dane przykladowe\n");
        printf(" 0. Wyjscie\n");
        opcja = wczytaj_liczbe("Wybor: ", 0, 14);

        switch (opcja) {
        case 1:  dodaj_pilkarza();    break;
        case 2:  edytuj_pilkarza();   break;
        case 3:  usun_pilkarza();     break;
        case 4:  lista_pilkarzy();    break;
        case 5:  dodaj_druzyne();     break;
        case 6:  dodaj_do_druzyny();  break;
        case 7:  usun_z_druzyny();    break;
        case 8:  lista_druzyn();      break;
        case 9:  utworz_mecz();       break;
        case 10: wpisz_wynik();       break;
        case 11: odwolaj_mecz();      break;
        case 12: utworz_lige();       break;
        case 13: terminarz();         break;
        case 14: dane_przykladowe();  break;
        }
    } while (opcja != 0);

    return 0;
}