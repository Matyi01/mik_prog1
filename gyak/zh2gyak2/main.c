#include <stdio.h>
#include <stdlib.h>

void feladat1();
int sorokSzama(const char *fajlnev);
int beolvas(const char *fajlnev, int *adatok, int n);
double atlag(const int *adatok, int n);
int legjobb(const int *adatok, int n);
int legrosszabb(const int *adatok, int n);
int osztalyzat(int szazalek);
void osztalyzatokKiszamol(const int *adatok, int *jegyek, int n);
void kiir(const int *jegyek, int n);

int main()
{
    feladat1();
    return 0;
}

void feladat1()
{
    const char *fajl = "adat.txt";

    int n = sorokSzama(fajl);
    if (n < 0)
    {
        return;
    }
    if (n == 0)
    {
        printf("A fajl ures.\n");
        return;
    }

    int *adatok = malloc(n * sizeof(int));
    int *jegyek = malloc(n * sizeof(int));
    if (adatok == NULL || jegyek == NULL)
    {
        printf("Hiba: nem sikerult memoriat foglalni.\n");
        free(adatok);
        free(jegyek);
        return;
    }

    if (beolvas(fajl, adatok, n) != n)
    {
        printf("Hiba a beolvasasnal.\n");
        free(adatok);
        free(jegyek);
        return;
    }

    printf("Az eredmenyek atlaga: %.2f\n", atlag(adatok, n));
    printf("A legjobb eredmeny: %d\n", legjobb(adatok, n));
    printf("A legrosszabb eredmeny: %d\n", legrosszabb(adatok, n));
    osztalyzatokKiszamol(adatok, jegyek, n);
    kiir(jegyek, n);

    free(adatok);
    free(jegyek);
}

int sorokSzama(const char *fajlnev)
{
    FILE *f = fopen(fajlnev, "r");
    if (f == NULL)
    {
        perror("fopen");
        return -1;
    }

    int x;
    int db = 0;

    while (fscanf(f, "%d", &x) == 1)
    {
        db++;
    }

    fclose(f);

    return db;
}

int beolvas(const char *fajlnev, int *adatok, int n)
{
    FILE *f = fopen(fajlnev, "r");
    if (f == NULL)
    {
        perror("fopen");
        return -1;
    }

    int x;
    int i = 0;

    while (i < n && fscanf(f, "%d", &x) == 1)
    {
        adatok[i++] = x;
    }

    fclose(f);

    return i;
}

double atlag(const int *adatok, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += adatok[i];
    }
    return (double)sum / n;
}

int legjobb(const int *adatok, int n)
{
    int max = adatok[0];
    for (int i = 1; i < n; i++)
    {
        if (adatok[i] > max)
        {
            max = adatok[i];
        }
    }
    return max;
}

int legrosszabb(const int *adatok, int n)
{
    int min = adatok[0];
    for (int i = 1; i < n; i++)
    {
        if (adatok[i] < min)
        {
            min = adatok[i];
        }
    }
    return min;
}

int osztalyzat(int szazalek)
{
    if (szazalek < 40)
    {
        return 1;
    }
    if (szazalek < 55)
    {
        return 2;
    }
    if (szazalek < 70)
    {
        return 3;
    }
    if (szazalek < 85)
    {
        return 4;
    }
    return 5;
}

void osztalyzatokKiszamol(const int *adatok, int *jegyek, int n)
{
    for (int i = 0; i < n; i++)
    {
        jegyek[i] = osztalyzat(adatok[i]);
    }
}

void kiir(const int *jegyek, int n)
{
    int db[5] = {0};
    for (int i = 0; i < n; i++)
    {
        db[jegyek[i] - 1]++;
    }
    printf("Átváltoztatástan: %d db 1-es, %d db 2-es, %d db 3-as, %d db 4-es és %d db 5-ös.\n",
           db[0], db[1], db[2], db[3], db[4]);
}
