#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    srand(time(NULL));

    FILE *f = fopen("adat2.txt", "r");
    if (f == NULL)
    {
        perror("fopen");
        return;
    }

    char nev[50];
    char haz[50];
    int evfolyam = 0;
    int n = 0;
    while (fscanf(f, " %49[^\t]\t%49[^\t]\t%d", nev, haz, &evfolyam) == 3)
    {
        n++;
    }
    if (n == 0)
    {
        printf("A fajl ures.\n");
        fclose(f);
        return;
    }

    rewind(f);
    int i = 0;
    Varazslo *tanulok = malloc(n * sizeof(Varazslo));
    if (tanulok == NULL)
    {
        printf("Malloc hiba.\n");
        fclose(f);
        return;
    }

    while (i < n && fscanf(f, " %49[^\t]\t%49[^\t]\t%d",
                           tanulok[i].nev, tanulok[i].haz, &tanulok[i].evfolyam) == 3)
    {
        tanulok[i].jegy = 0;
        i++;
    }

    for (int i = 0; i < n; i++)
    {
        printf("Nev: %s, haz: %s, evfolyam: %d\n", tanulok[i].nev, tanulok[i].haz, tanulok[i].evfolyam);

        if (tanulok[i].haz[0] == 'G')
        {
            tanulok[i].jegy = 1 + rand() % 4;
            printf("Random jegy: %d\n", tanulok[i].jegy);
        }
        else
        {
            int mod = 0;
            while (mod < 1 || mod > 2)
            {
                printf("Jegy megadasa:\n1 - manualis\n2 - random\n");
                scanf("%d", &mod);
            }
            if (mod == 1)
            {
                int jegy = 0;
                while (jegy < 1 || jegy > 6)
                {
                    printf("Jegy: ");
                    scanf("%d", &jegy);
                }
                tanulok[i].jegy = jegy;
            }
            else
            {
                if (tanulok[i].haz[0] == 'H')
                {
                    tanulok[i].jegy = 1 + rand() % 6;
                }
                else
                {
                    tanulok[i].jegy = 3 + rand() % 4;
                }
                printf("Random jegy: %d\n", tanulok[i].jegy);
            }
        }
    }

    fclose(f);

    FILE *ki = fopen("ki.txt", "w");
    if (ki == NULL)
    {
        perror("fopen");
        free(tanulok);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(ki, "Név: %s\tHáz: %s\tÉvfolyam: %d\tÉrdemjegy: %d\n",
                tanulok[i].nev, tanulok[i].haz, tanulok[i].evfolyam, tanulok[i].jegy);
    }

    fclose(ki);
    printf("Goodbye.\n");

    free(tanulok);
}