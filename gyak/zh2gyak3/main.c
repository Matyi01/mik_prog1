#include <stdio.h>
#include <stdlib.h>

void feladat1();

int main()
{
    feladat1();

    return 0;
}

void feladat1()
{
    FILE *f = fopen("adat.txt", "r");
    if (f == NULL)
    {
        perror("fopen");
        return;
    }

    int x = 0;
    int n = 0;

    while (fscanf(f, "%d", &x) == 1)
    {
        n++;
    }

    rewind(f);

    int *adatok = malloc(n * sizeof(int));
    int i = 0;

    while (fscanf(f, "%d", &x) == 1)
    {
        adatok[i++] = x;
    }

    int min = adatok[0];
    int max = adatok[0];
    int sum = 0;
    int db[5] = {0};

    for (int i = 0; i < n; i++)
    {
        if (adatok[i] < min)
        {
            min = adatok[i];
        }

        if (adatok[i] > max)
        {
            max = adatok[i];
        }

        sum += adatok[i];

        if (adatok[i] < 40)
        {
            db[0]++;
        }
        else if (adatok[i] < 55)
        {
            db[1]++;
        }
        else if (adatok[i] < 70)
        {
            db[2]++;
        }
        else if (adatok[i] < 85)
        {
            db[3]++;
        }
        else
        {
            db[4]++;
        }
    }

    printf("A legjobb eredmeny: %d\n", max);
    printf("A legrosszabb eredmeny: %d\n", min);
    printf("Az eredmenyek atlaga: %.2f\n", (double)sum / n);
    printf("Atvaltoztatastan: %d db 1-es, %d db 2-es, %d db 3-as, %d db 4-es és %d db 5-os.\n", db[0], db[1], db[2], db[3], db[4]);

    fclose(f);
    free(adatok);
}