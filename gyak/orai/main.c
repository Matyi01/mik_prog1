#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct hallgato
{
    char nev[21];
    int evfolyam;
    int pont;
} hallgato;

int FajlHossz(char *fajlNev, int *tombNagysag);
int Beolvas(char *fajlNev, int tombHossz, hallgato *tomb);
void Listaz(hallgato *tomb, int tombHossz, char *uzenet);
void Verseny(hallgato *tomb, int tombHossz);
void Levonas(hallgato *tomb, int tombHossz);
void Nyertes(hallgato *tomb, int tombHossz);
int FajlbaIr(hallgato *tomb, int tombHossz);

int main()
{

    int tombNagysag = 0;

    hallgato *szakest = NULL;

    int menu = 0;

    while (menu != 7)
    {

        printf("Mit szeretne tenni?\n1 - Adatok beolvasasa\n2 - Hallgatok listazasa\n3 - Verseny\n");
        printf("4 - Pontlevonas\n5 - Nyertes kivalasztasa\n6 - Fajlba iras\n7 - Kilepes\n");

        scanf("%d", &menu);

        char fajl[21];

        switch (menu)
        {
        case 1:
            printf("Adja meg a fajl eleresi utvonalat!\n");
            scanf("%s", fajl);

            if (FajlHossz(fajl, &tombNagysag))
            {
                printf("Hiba tortent a fajl megnyitasakor!\n");
                return 1;
            }

            szakest = malloc(tombNagysag * sizeof(hallgato));

            if (Beolvas(fajl, tombNagysag, szakest))
            {
                printf("Hiba tortent az adatok beolvasasakor!\n");
                return 1;
            }

            break;

        case 2:
            Listaz(szakest, tombNagysag, "A szakest resztvevoi:\n");

            break;

        case 3:
            Verseny(szakest, tombNagysag);

            break;

        case 4:
            Levonas(szakest, tombNagysag);

            break;

        case 5:
            Nyertes(szakest, tombNagysag);

            break;

        case 6:
            if (FajlbaIr(szakest, tombNagysag))
            {
                printf("Hiba az adatok kiirasakor!\n");
                return 1;
            }

            break;

        case 7:
            printf("A program kilep.\n");
            return 0;

        default:
            printf("Nincs ilyen valasztasi lehetoseg!\n");
            break;
        }
    }

    return 0;
}

int FajlHossz(char *fajlNev, int *tombNagysag)
{

    FILE *bemenet = NULL;

    if (!(bemenet = fopen(fajlNev, 'r')))
    {
        return 1;
    }

    int c;

    while ((c = fgetc(bemenet)) != EOF)
    {
        if (c == '\n')
        {
            *tombNagysag += 1;
        }
    }

    fclose(bemenet);
    return 0;
}

int Beolvas(char *fajlNev, int tombHossz, hallgato *tomb)
{

    FILE *bemenet = NULL;

    if (!(bemenet = fopen(fajlNev, "r")))
    {
        return 1;
    }

    for (int i = 0; i < tombHossz; i++)
    {
        fscanf(bemenet, "%s", tomb[i].nev);
        fscanf(bemenet, "%d", &tomb[i].evfolyam);
        tomb[i].pont = 0;
    }

    fclose(bemenet);
    return 0;
}

void Listaz(hallgato *tomb, int tombHossz, char *uzenet)
{

    printf("%s", uzenet);

    for (int i = 0; i < tombHossz; i++)
    {
        printf("Nev: %s\t", tomb[i].nev);
        printf("Evfolyam: %s\t", tomb[i].evfolyam);
        printf("Pontszam: %s\n", tomb[i].pont);
    }
}

void Verseny(hallgato *tomb, int tombHossz)
{

    srand(time(NULL));

    for (int i = 0; i < tombHossz; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            int kapottPont = rand() % 101;
            tomb[i].pont += kapottPont;
        }
    }
}

void Levonas(hallgato *tomb, int tombHossz)
{

    Listaz(tomb, tombHossz, "Hanyadik hallgato viselkedik rosszul?\n");
    int sorSzam = 0;
    scanf("%d", &sorSzam);
    sorSzam -= 1;

    if (sorSzam < 0 || sorSzam >= tombHossz)
    {
        printf("Nincs ilyen hallgato.\n");
    }
    else
    {
        if (tomb[sorSzam].pont < 100)
        {
            tomb[sorSzam].pont = 0;
        }
        else
        {
            tomb[sorSzam].pont -= 100;
        }
    }
}

void Nyertes(hallgato *tomb, int tombHossz)
{
    int max = tomb[0].pont;
    int maxIndex = 0;

    for (int i = 1; i < tombHossz; i++)
    {
        if (tomb[i].pont > max)
        {
            max = tomb[i].pont;
            maxIndex = i;
        }
    }

    printf("A gyoztes hallgato neve: %s, evfolyama: %d, pontszama: %d\n",
           tomb[maxIndex].nev, tomb[maxIndex].evfolyam, tomb[maxIndex].pont);
}

int FajlbaIr(hallgato *tomb, int tombHossz)
{

    FILE *kimenet = NULL;

    if (!(kimenet = fopen("ki.txt", 'w')))
    {
        return 1;
    }

    for (int i = 0; i < tombHossz; i++)
    {
        fprintf(kimenet, "%s\t%d\t%d\n", tomb[i].nev, tomb[i].evfolyam, tomb[i].pont);
    }

    fclose(kimenet);
    return 0;
}
