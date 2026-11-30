#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BEJEGYZES 100
#define NEV_HOSSZ 50
#define TEL_HOSSZ 20
#define EMAIL_HOSSZ 50
#define MAX_VERSENYZO 100
#define VNEV_HOSSZ 50
#define ORSZAG_HOSSZ 30

typedef struct
{
    char nev[NEV_HOSSZ];
    char telefon[TEL_HOSSZ];
    char email[EMAIL_HOSSZ];
} Bejegyzes;

typedef struct
{
    char nev[VNEV_HOSSZ];
    char orszag[ORSZAG_HOSSZ];
    int pont;
} Versenyzo;

void feladat4();
int beolvas(const char *fajlnev, Bejegyzes konyv[]);
void ment(const char *fajlnev, Bejegyzes konyv[], int db);
void beker(const char *kerdes, char *cel, int meret);
int szam_beker();
void listaz(Bejegyzes konyv[], int db);
void kereses(Bejegyzes konyv[], int db, int mezo);
void ujBejegyzes(Bejegyzes konyv[], int *db);
void modosit(Bejegyzes konyv[], int db);

void feladat5();
int versenyzoBeolvas(const char *fajlnev, Versenyzo v[]);
void versenyeztet(Versenyzo v[], int db);
void rendez(Versenyzo v[], int db);
void versenyzoListaz(Versenyzo v[], int db, int minPont);
void paratlanKiir(const char *fajlnev, Versenyzo v[], int db);

void feladat1();
void feladat2();
void feladat3();

int main()
{

    printf("=== 1. FELADAT ===\n");
    feladat1();

    printf("\n=== 2. FELADAT ===\n");
    feladat2();

    printf("\n=== 3. FELADAT ===\n");
    feladat3();

    printf("\n=== 4. FELADAT ===\n");
    feladat4();

    printf("\n=== 5. FELADAT ===\n");
    feladat5();

    return 0;
}

void feladat1()
{

    int hossz;

    printf("Hany karakteres a jelszava? ");
    scanf("%d", &hossz);

    char jelszo[hossz + 1];

    printf("Adja meg a jelszavat: ");
    scanf("%s", jelszo);

    // Kisbetűk ABC sorrendben (26 elem)
    char kisbetuk[] = {
        'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
        'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};

    // Nagybetűk ABC sorrendben (26 elem)
    char nagybetuk[] = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
        'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

    // Speciális karakterek (30 elem)
    char specialis[] = {
        '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
        '-', '_', '+', '=', '{', '}', '[', ']', '|', '\\',
        ':', ';', '"', '\'', '<', '>', ',', '.', '?', '/'};

    // Számok (10 elem)
    char szamok[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

    int valodi_hossz = strlen(jelszo);
    int eleg_hosszu = (valodi_hossz >= 8);
    int van_kis = 0, van_nagy = 0, van_szam = 0, van_spec = 0;

    for (int i = 0; i < valodi_hossz; i++)
    {
        for (int j = 0; j < 26; j++)
        {
            if (jelszo[i] == kisbetuk[j])
                van_kis = 1;
            if (jelszo[i] == nagybetuk[j])
                van_nagy = 1;
        }
        for (int j = 0; j < 10; j++)
        {
            if (jelszo[i] == szamok[j])
                van_szam = 1;
        }
        for (int j = 0; j < 30; j++)
        {
            if (jelszo[i] == specialis[j])
                van_spec = 1;
        }
    }

    if (eleg_hosszu && van_kis && van_nagy && van_spec && van_szam)
    {
        printf("A jelszo megfelel!\n");
    }
    else
    {
        printf("A jelszo nem felel meg!\n");
        if (!eleg_hosszu)
            printf("- Nem elegge hosszu (minimum 8 karakter szukseges)!\n");
        if (!van_kis)
            printf("- Nincsen benne kisbetu!\n");
        if (!van_nagy)
            printf("- Nincsen benne nagybetu!\n");
        if (!van_szam)
            printf("- Nincsen benne szam!\n");
        if (!van_spec)
            printf("- Nincsen benne specialis karakter!\n");
    }
}

void feladat2()
{
    int hossz;
    printf("Hany karakteres a szoveg? ");
    scanf("%d", &hossz);
    getchar();

    char szoveg[hossz + 2];
    printf("Adja meg a szoveget:\n");
    fgets(szoveg, sizeof(szoveg), stdin);
    szoveg[strcspn(szoveg, "\n")] = '\0';

    char karakterek[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";
    int elofordulas[63] = {0};
    int kisbetuk = 0, nagybetuk = 0, szamjegyek = 0, szokozok = 0;
    int tenyleges_hossz = strlen(szoveg);

    for (int i = 0; i < tenyleges_hossz; i++)
    {
        char *talalat = strchr(karakterek, szoveg[i]);
        if (talalat != NULL)
        {
            int index = talalat - karakterek;
            elofordulas[index]++;

            if (index < 26)
                kisbetuk++;
            else if (index < 52)
                nagybetuk++;
            else if (index < 62)
                szamjegyek++;
            else
                szokozok++;
        }
    }

    int max_db = 0;
    char max_karakter = '\0';
    for (int i = 0; i < 63; i++)
    {
        if (elofordulas[i] > max_db)
        {
            max_db = elofordulas[i];
            max_karakter = karakterek[i];
        }
    }

    printf("Kisbetuk szama: %d\n", kisbetuk);
    printf("Nagybetuk szama: %d\n", nagybetuk);
    printf("Szamjegyek szama: %d\n", szamjegyek);
    printf("Szokozok szama: %d\n", szokozok);

    if (max_db > 0)
    {
        if (max_karakter == ' ')
            printf("Legtobbszor elofordulo karakter: ' ' (szokoz) (%d alkalommal)\n", max_db);
        else
            printf("Legtobbszor elofordulo karakter: '%c' (%d alkalommal)\n", max_karakter, max_db);
    }
}

void feladat3()
{
    FILE *fajl = fopen("homerseklet.txt", "r");
    if (fajl == NULL)
    {
        printf("Nem sikerult megnyitni a fajlt!\n");
        return;
    }

    // 1. menet: megszamoljuk, hany meres van a fajlban
    int db = 0;
    double ertek;
    while (fscanf(fajl, "%lf", &ertek) == 1)
    {
        db++;
    }

    if (db == 0)
    {
        printf("A fajl ures!\n");
        fclose(fajl);
        return;
    }

    // pontosan annyi helyet foglalunk, ahany meres van
    double homersekletek[db];

    // 2. menet: visszaugrunk a fajl elejere es beolvassuk az ertekeket
    rewind(fajl);
    for (int i = 0; i < db; i++)
    {
        fscanf(fajl, "%lf", &homersekletek[i]);
    }
    fclose(fajl);

    // minimum, maximum, osszeg
    double minimum = homersekletek[0];
    double maximum = homersekletek[0];
    double osszeg = 0;

    for (int i = 0; i < db; i++)
    {
        if (homersekletek[i] < minimum)
            minimum = homersekletek[i];
        if (homersekletek[i] > maximum)
            maximum = homersekletek[i];
        osszeg += homersekletek[i];
    }

    double atlag = osszeg / db;

    // egy nap 1440 perc, a meresek egyenletesen oszlanak el
    double ido_kozok = 1440.0 / db;

    // a 6:00 (360. perc) es a 14:00 (840. perc) legkozelebbi merese
    int index_6 = (int)(360 / ido_kozok + 0.5);
    int index_14 = (int)(840 / ido_kozok + 0.5);

    // ne lepjunk ki a tombbol
    if (index_6 > db - 1)
        index_6 = db - 1;
    if (index_14 > db - 1)
        index_14 = db - 1;

    printf("Meresek szama: %d\n", db);
    printf("Napi minimum homerseklet: %.2f C\n", minimum);
    printf("Napi maximum homerseklet: %.2f C\n", maximum);
    printf("Ket meres kozott eltelt ido: %.2f perc\n", ido_kozok);
    printf("Homerseklet 6:00-kor (legkozelebbi meres, %d. perc): %.2f C\n",
           (int)(index_6 * ido_kozok), homersekletek[index_6]);
    printf("Homerseklet 14:00-kor (legkozelebbi meres, %d. perc): %.2f C\n",
           (int)(index_14 * ido_kozok), homersekletek[index_14]);
    printf("Napi kozephomerseklet: %.2f C\n", atlag);
}

void feladat4()
{
    Bejegyzes konyv[MAX_BEJEGYZES];
    int db = beolvas("telefonkonyv.txt", konyv);
    int valasztas;

    do
    {
        printf("\n===== TELEFONKONYV =====\n");
        printf("1 - Osszes bejegyzes listazasa\n");
        printf("2 - Kereses nev alapjan\n");
        printf("3 - Kereses telefonszam alapjan\n");
        printf("4 - Bejegyzes modositasa\n");
        printf("5 - Uj bejegyzes felvetele\n");
        printf("0 - Kilepes (mentes)\n");
        printf("Valasztas: ");
        valasztas = szam_beker();

        switch (valasztas)
        {
        case 1:
            listaz(konyv, db);
            break;
        case 2:
            kereses(konyv, db, 1);
            break;
        case 3:
            kereses(konyv, db, 2);
            break;
        case 4:
            modosit(konyv, db);
            break;
        case 5:
            ujBejegyzes(konyv, &db);
            break;
        case 0:
            break;
        default:
            printf("Ervenytelen menupont!\n");
        }
    } while (valasztas != 0);

    ment("telefonkonyv.txt", konyv, db);
    printf("A telefonkonyv elmentve (%d bejegyzes). Viszlat!\n", db);
}

// Beolvasas fajlbol, visszaadja a bejegyzesek szamat
int beolvas(const char *fajlnev, Bejegyzes konyv[])
{
    FILE *fajl = fopen(fajlnev, "r");
    if (fajl == NULL)
    {
        printf("Nem sikerult megnyitni: %s\n", fajlnev);
        return 0;
    }

    char sor[200];
    int db = 0;

    while (db < MAX_BEJEGYZES && fgets(sor, sizeof(sor), fajl) != NULL)
    {
        sor[strcspn(sor, "\r\n")] = '\0';
        if (sor[0] == '\0')
            continue;

        int talalt = sscanf(sor, "%49[^\t]\t%19[^\t]\t%49[^\n]",
                            konyv[db].nev,
                            konyv[db].telefon,
                            konyv[db].email);
        if (talalt == 3)
            db++;
    }

    fclose(fajl);
    return db;
}

void ment(const char *fajlnev, Bejegyzes konyv[], int db)
{
    FILE *fajl = fopen(fajlnev, "w");
    if (fajl == NULL)
    {
        printf("Nem sikerult menteni!\n");
        return;
    }

    for (int i = 0; i < db; i++)
    {
        fprintf(fajl, "%s\t%s\t%s\n", konyv[i].nev, konyv[i].telefon, konyv[i].email);
    }

    fclose(fajl);
}

// Egy teljes sort (szokozokkel egyutt) beker
void beker(const char *kerdes, char *cel, int meret)
{
    printf("%s", kerdes);
    fgets(cel, meret, stdin);
    cel[strcspn(cel, "\r\n")] = '\0';
}

// Egesz szamot ker be; hibas bevitelnel -1-et ad vissza
int szam_beker()
{
    char sor[20];
    int szam;

    if (fgets(sor, sizeof(sor), stdin) == NULL)
        return -1;
    if (sscanf(sor, "%d", &szam) != 1)
        return -1;
    return szam;
}

void listaz(Bejegyzes konyv[], int db)
{
    if (db == 0)
    {
        printf("A telefonkonyv ures!\n");
        return;
    }

    printf("\n%-4s %-25s %-16s %s\n", "Sz.", "Nev", "Telefonszam", "E-mail");
    for (int i = 0; i < db; i++)
    {
        printf("%-4d %-25s %-16s %s\n", i + 1, konyv[i].nev, konyv[i].telefon, konyv[i].email);
    }
}

// mezo: 1 = nev alapjan, 2 = telefonszam alapjan (reszlet is eleg)
void kereses(Bejegyzes konyv[], int db, int mezo)
{
    char keresett[NEV_HOSSZ];

    if (mezo == 1)
        beker("Adja meg a keresett nevet (vagy egy reszletet): ", keresett, sizeof(keresett));
    else
        beker("Adja meg a keresett telefonszamot (vagy egy reszletet): ", keresett, sizeof(keresett));

    int talalatok = 0;

    for (int i = 0; i < db; i++)
    {
        char *hol;
        if (mezo == 1)
            hol = strstr(konyv[i].nev, keresett);
        else
            hol = strstr(konyv[i].telefon, keresett);

        if (hol != NULL)
        {
            if (talalatok == 0)
                printf("\n%-4s %-25s %-16s %s\n", "Sz.", "Nev", "Telefonszam", "E-mail");
            printf("%-4d %-25s %-16s %s\n", i + 1, konyv[i].nev, konyv[i].telefon, konyv[i].email);
            talalatok++;
        }
    }

    if (talalatok == 0)
        printf("Nincs talalat!\n");
}

void ujBejegyzes(Bejegyzes konyv[], int *db)
{
    if (*db >= MAX_BEJEGYZES)
    {
        printf("A telefonkonyv megtelt!\n");
        return;
    }

    beker("Nev: ", konyv[*db].nev, NEV_HOSSZ);
    beker("Telefonszam: ", konyv[*db].telefon, TEL_HOSSZ);
    beker("E-mail: ", konyv[*db].email, EMAIL_HOSSZ);
    (*db)++;

    printf("Bejegyzes felveve!\n");
}

void modosit(Bejegyzes konyv[], int db)
{
    if (db == 0)
    {
        printf("A telefonkonyv ures!\n");
        return;
    }

    listaz(konyv, db);
    printf("Melyik bejegyzest modositja (sorszam)? ");
    int sorszam = szam_beker();

    if (sorszam < 1 || sorszam > db)
    {
        printf("Ervenytelen sorszam!\n");
        return;
    }
    int i = sorszam - 1;

    printf("\nMelyik mezot modositja?\n");
    printf("1 - Nev (%s)\n", konyv[i].nev);
    printf("2 - Telefonszam (%s)\n", konyv[i].telefon);
    printf("3 - E-mail (%s)\n", konyv[i].email);
    printf("Valasztas: ");
    int mezo = szam_beker();

    char uj[NEV_HOSSZ];
    beker("Uj ertek: ", uj, sizeof(uj));

    if (uj[0] == '\0')
    {
        printf("Ures ertek, nem modositottam semmit.\n");
        return;
    }

    if (mezo == 1)
        strcpy(konyv[i].nev, uj);
    else if (mezo == 2)
    {
        uj[TEL_HOSSZ - 1] = '\0';
        strcpy(konyv[i].telefon, uj);
    }
    else if (mezo == 3)
        strcpy(konyv[i].email, uj);
    else
    {
        printf("Ervenytelen mezo!\n");
        return;
    }

    printf("Bejegyzes modositva!\n");
}

void feladat5()
{
    srand(time(NULL));

    Versenyzo versenyzok[MAX_VERSENYZO];
    int db = versenyzoBeolvas("versenyzok.txt", versenyzok);

    if (db == 0)
    {
        printf("Nincs versenyzo, a verseny elmarad!\n");
        return;
    }

    versenyeztet(versenyzok, db);
    rendez(versenyzok, db);

    printf("\n===== VEGEREDMENY =====\n");
    versenyzoListaz(versenyzok, db, 0);

    int x;
    printf("\nHany pontot ertek el legalabb? ");
    scanf("%d", &x);

    printf("\nLegalabb %d pontot elerok:\n", x);
    versenyzoListaz(versenyzok, db, x);

    paratlanKiir("kimenet.txt", versenyzok, db);
}

// Beolvasas fajlbol (Nev \t orszag), visszaadja a versenyzok szamat
int versenyzoBeolvas(const char *fajlnev, Versenyzo v[])
{
    FILE *fajl = fopen(fajlnev, "r");
    if (fajl == NULL)
    {
        printf("Nem sikerult megnyitni: %s\n", fajlnev);
        return 0;
    }

    char sor[200];
    int db = 0;

    while (db < MAX_VERSENYZO && fgets(sor, sizeof(sor), fajl) != NULL)
    {
        sor[strcspn(sor, "\r\n")] = '\0';
        if (sor[0] == '\0')
            continue;

        int talalt = sscanf(sor, "%49[^\t]\t%29[^\n]", v[db].nev, v[db].orszag);
        if (talalt == 2)
        {
            v[db].pont = 0; // mindenki nulla pontrol indul
            db++;
        }
    }

    fclose(fajl);
    return db;
}

// Mindenki harom zsuritagtol kap 1-10 kozotti pontot
void versenyeztet(Versenyzo v[], int db)
{
    for (int i = 0; i < db; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            v[i].pont += rand() % 10 + 1;
        }
    }
}

// Csokkeno sorrend pontszam szerint (buborekrendezes)
void rendez(Versenyzo v[], int db)
{
    for (int i = 0; i < db - 1; i++)
    {
        for (int j = 0; j < db - 1 - i; j++)
        {
            if (v[j].pont < v[j + 1].pont)
            {
                Versenyzo csere = v[j];
                v[j] = v[j + 1];
                v[j + 1] = csere;
            }
        }
    }
}

// Kilistazza azokat, akik elertek legalabb minPont pontot
// (a rendezes miatt a sorszam egyben a helyezes)
void versenyzoListaz(Versenyzo v[], int db, int minPont)
{
    int talalatok = 0;

    for (int i = 0; i < db; i++)
    {
        if (v[i].pont >= minPont)
        {
            if (talalatok == 0)
                printf("%-8s %-25s %-15s %s\n", "Helyezes", "Nev", "Orszag", "Pont");
            printf("%-8d %-25s %-15s %d\n", i + 1, v[i].nev, v[i].orszag, v[i].pont);
            talalatok++;
        }
    }

    if (talalatok == 0)
        printf("Nincs ilyen versenyzo!\n");
}

// Kimeneti fajlba irja a paratlan pontszamuak osszes adatat (helyezessel)
void paratlanKiir(const char *fajlnev, Versenyzo v[], int db)
{
    FILE *fajl = fopen(fajlnev, "w");
    if (fajl == NULL)
    {
        printf("Nem sikerult letrehozni a kimeneti fajlt!\n");
        return;
    }

    int darab = 0;

    for (int i = 0; i < db; i++)
    {
        if (v[i].pont % 2 != 0)
        {
            fprintf(fajl, "%d\t%s\t%s\t%d\n", i + 1, v[i].nev, v[i].orszag, v[i].pont);
            darab++;
        }
    }

    fclose(fajl);
    printf("\nParatlan pontszamu versenyzok (%d fo) kiirva: %s\n", darab, fajlnev);
}
