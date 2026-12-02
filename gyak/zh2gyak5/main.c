#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char nev[50];
    char haz[50];
    int evfolyam;
    int jegy;
} Varazslo;

void feladat2();

int main()
{
    feladat2();
    return 0;
}

void feladat2()
{
    FILE *f = fopen("adat2.txt", "r");
    if (f == NULL)
    {
        perror("fopen");
        return;
    }

    char nev[50];
    char haz[50];
    int evfolyam;
    int n;
    while (fscanf(f, " %49[^\t]\t%49[^\t]\t%d", nev, haz, &evfolyam) == 3)
    {
        n++;
    }
    rewind(f);

    Varazslo *tanulok = malloc(n * sizeof(Varazslo));
    int i = 0;
    while (fscanf(f, " %49[^\t]\t%49[^\t]\t%d", tanulok[i].nev, tanulok[i].haz, &tanulok[i].evfolyam) == 3)
    {
        tanulok[i].jegy = 0;
        i++;
    }
    fclose(f);
}