#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct hallgato
{
    char nev[21];
    int evfolyam;
    int pont;
} hallgato;

int main(void)
{
    FILE *f = fopen("adat.txt", "r");
    if (f == NULL)
    {
        perror("fopen");
        return 1;
    }

    int db = 0;
    char sor[256];
    int ujSor = 1;

    while (fgets(sor, sizeof sor, f) != NULL)
    {
        if (ujSor)
        {
            db++;
        }
        ujSor = (strchr(sor, '\n') != NULL);
    }

    rewind(f);

    hallgato *tomb = malloc(db * sizeof(hallgato));
    if (tomb == NULL)
    {
        printf("Nincs eleg memoria!\n");
        fclose(f);
        return 1;
    }

    for (int i = 0; i < db; i++)
    {
        int beolvasott = fscanf(f, "%20s %d", tomb[i].nev, &tomb[i].evfolyam);
        if (beolvasott != 2)
        {
            printf("Hibas sor a fajlban (%d. hallgato)!\n", i + 1);
            free(tomb);
            fclose(f);
            return 1;
        }
        tomb[i].pont = 0;
    }

    for (int i = 0; i < db; i++)
    {
        printf("Nev: %s, Evfolyam: %d, Pont: %d\n", tomb[i].nev, tomb[i].evfolyam, tomb[i].pont);
    }

    free(tomb);
    fclose(f);
    return 0;
}