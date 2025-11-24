#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

struct PGM
{
    char nazwa[50];
    int szerokosc;
    int wysokosc;
    int skala_szarosci;
    int** piksele;
};

int wczytaj_liczbe(FILE* plik, int* liczba)
{
    int c;
    int wartosc = 0;

    while (1)
    {
        c = fgetc(plik);
        if (c == EOF)
        {
            return 0;
        }

        if (c == '#')
        {
            while (c != '\n' && c != EOF)
            {
                c = fgetc(plik);
            }
            continue;
        }

        if (isspace(c))
        {
            continue;
        }

        break;
    }

    if (!isdigit(c))
    {
        return 0;
    }

    while (isdigit(c))
    {
        wartosc = wartosc * 10 + (c - '0');
        c = fgetc(plik);
    }

    if (c != EOF)
    {
        ungetc(c, plik);
    }

    *liczba = wartosc;
    return 1;
}

void pgm_zwolnij(struct PGM* obraz)
{
    if (obraz->piksele != NULL)
    {
        for (int i = 0; i < obraz->wysokosc; i++)
        {
            free(obraz->piksele[i]);
        }
        free(obraz->piksele);
        obraz->piksele = NULL;
    }
}

void pgm_odczyt(struct PGM* obraz, char* nazwa)
{
    FILE* plik = fopen(nazwa, "r");
    if (plik == NULL)
    {
        printf("Nie mozna otworzyc pliku %s\n", nazwa);
        return;
    }

    pgm_zwolnij(obraz);

    char format[3];
    if (fscanf(plik, "%2s", format) != 1)
    {
        printf("Blad odczytu naglowka\n");
        fclose(plik);
        return;
    }

    if (strcmp(format, "P2") != 0)
    {
        printf("Nieobslugiwany format: %s (oczekiwano P2)\n", format);
        fclose(plik);
        return;
    }

    if (!wczytaj_liczbe(plik, &obraz->szerokosc) ||
        !wczytaj_liczbe(plik, &obraz->wysokosc) ||
        !wczytaj_liczbe(plik, &obraz->skala_szarosci))
    {
        printf("Blad odczytu naglowka obrazu\n");
        fclose(plik);
        return;
    }

    obraz->piksele = (int**)malloc(obraz->wysokosc * sizeof(int*));
    if (obraz->piksele == NULL)
    {
        printf("Blad alokacji pamieci\n");
        fclose(plik);
        return;
    }

    for (int i = 0; i < obraz->wysokosc; i++)
    {
        obraz->piksele[i] = (int*)malloc(obraz->szerokosc * sizeof(int));
        if (obraz->piksele[i] == NULL)
        {
            for (int k = 0; k < i; k++)
                free(obraz->piksele[k]);
            free(obraz->piksele);
            obraz->piksele = NULL;
            printf("Blad alokacji pamieci\n");
            fclose(plik);
            return;
        }
    }

    for (int i = 0; i < obraz->wysokosc; i++)
    {
        for (int j = 0; j < obraz->szerokosc; j++)
        {
            if (!wczytaj_liczbe(plik, &obraz->piksele[i][j]))
            {
                obraz->piksele[i][j] = 0;
            }
        }
    }

    fclose(plik);
    strcpy(obraz->nazwa, nazwa);
    printf("Poprawnie odczytano plik %s\n\n", nazwa);
}

void pgm_zapis(struct PGM* obraz, char* nazwa)
{
    if (obraz->piksele == NULL)
    {
        printf("Nie udalo sie wczytac pliku\n");
        return;
    }

    FILE* plik = fopen(nazwa, "w");
    if (plik == NULL)
    {
        printf("Nie udalo sie otworzyc pliku\n");
        return;
    }

    fprintf(plik, "P2\n%d %d\n%d\n",
        obraz->szerokosc,
        obraz->wysokosc,
        obraz->skala_szarosci);

    for (int i = 0; i < obraz->wysokosc; i++)
    {
        for (int j = 0; j < obraz->szerokosc; j++)
        {
            fprintf(plik, "%d ", obraz->piksele[i][j]);
        }
        fprintf(plik, "\n");
    }
    fclose(plik);
    printf("Poprawnie zapisano plik %s\n\n", nazwa);
}

void pgm_obrot_90cw(struct PGM* obraz)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int stara_wys = obraz->wysokosc;
    int stara_szer = obraz->szerokosc;

    int** temp_tab = (int**)malloc(stara_szer * sizeof(int*));

    for (int i = 0; i < stara_szer; i++)
    {
        temp_tab[i] = (int*)malloc(stara_wys * sizeof(int));
    }

    for (int i = 0; i < stara_szer; i++)
    {
        for (int j = 0; j < stara_wys; j++)
        {
            temp_tab[i][j] = obraz->piksele[stara_wys - 1 - j][i];
        }
    }

    for (int i = 0; i < stara_wys; i++)
    {
        free(obraz->piksele[i]);
    }
    free(obraz->piksele);

    obraz->piksele = temp_tab;
    obraz->wysokosc = stara_szer;
    obraz->szerokosc = stara_wys;
}

void pgm_obrot(struct PGM* obraz, int kat)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int licznik = 0;

    if (kat == 90)
    {
        licznik = 1;
    }
    else if (kat == 180)
    {
        licznik = 2;
    }
    else if (kat == 270)
    {
        licznik = 3;
    }
    else
    {
        printf("Zly kat obrotu: %d\n\n", kat);
        return;
    }

    for (int i = 0; i < licznik; i++)
    {
        pgm_obrot_90cw(obraz);
    }

    printf("Wykonano obrot o %d stopni.\n\n", kat);
}

void pgm_negatyw(struct PGM* obraz)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int wys = obraz->wysokosc;
    int szer = obraz->szerokosc;
    int max = obraz->skala_szarosci;

    for (int i = 0; i < wys; i++)
    {
        for (int j = 0; j < szer; j++)
        {
            obraz->piksele[i][j] = max - obraz->piksele[i][j];
        }
    }

    printf("Zastosowano negatyw\n\n");
}

void pgm_histogram(struct PGM* obraz, char* nazwa_csv)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int max_wartosc = obraz->skala_szarosci;
    int zakres = max_wartosc + 1;

    int* hist = (int*)calloc(zakres, sizeof(int));

    double suma = 0;
    double licznik = 0;
    int min = max_wartosc;
    int max = 0;

    for (int i = 0; i < obraz->wysokosc; i++)
    {
        for (int j = 0; j < obraz->szerokosc; j++)
        {
            int temp = obraz->piksele[i][j];

            if (temp < 0)  
                temp = 0;
            if (temp > max_wartosc)
                temp = max_wartosc;

            hist[temp]++;

            suma += temp;
            licznik++;
            if (temp < min)
                min = temp;
            if (temp > max)
                max = temp;
        }
    }

    double srednia = suma / licznik;

    printf("minimalna wartosc piksela = %d\n", min);
    printf("maksymalna wartosc piksela = %d\n", max);
    printf("srednia wartosc piksela   = %.2f\n\n", srednia);

    FILE* plik = fopen(nazwa_csv, "w");
    if (plik == NULL)
    {
        printf("Nie mozna otworzyc pliku %s do zapisu histogramu\n", nazwa_csv);
        free(hist);
        return;
    }

    fprintf(plik, "wartosc;liczba_wystapien\n");
    for (int i = 0; i < zakres; i++)
    {
        fprintf(plik, "%d;%d\n", i, hist[i]);
    }

    fclose(plik);
    free(hist);

    printf("Zapisano histogram do pliku %s\n\n", nazwa_csv);
}

void pgm_odbicie_wzgledm_osi_pionowej(struct PGM* obraz)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int wys = obraz->wysokosc;
    int szer = obraz->szerokosc;

    for (int i = 0; i < wys; i++)
    {
        for (int j = 0; j < szer / 2; j++)
        {
            int temp = obraz->piksele[i][j];
            obraz->piksele[i][j] = obraz->piksele[i][szer - 1 - j];
            obraz->piksele[i][szer - 1 - j] = temp;
        }
    }

    printf("Wykonano odbicie wzgledem osi pionowej\n\n");
}

void pgm_odbicie_wzgledm_osi_poziomej(struct PGM* obraz)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int wys = obraz->wysokosc;
    int szer = obraz->szerokosc;

    for (int i = 0; i < wys / 2; i++)
    {
        int* temp = obraz->piksele[i];
        obraz->piksele[i] = obraz->piksele[wys - 1 - i];
        obraz->piksele[wys - 1 - i] = temp;
    }

    printf("Wykonano odbicie wzgledem osi poziomej\n\n");
}

void pgm_szum_pieprz_sol(struct PGM* obraz, int procent)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int wys = obraz->wysokosc;
    int szer = obraz->szerokosc;
    int max = obraz->skala_szarosci;

    for (int i = 0; i < wys; i++)
    {
        for (int j = 0; j < szer; j++)
        {
            int los = rand() % 100;

            if (los < procent)
            {
                int los2 = rand() % 2;
                if (los2 == 0)
                    obraz->piksele[i][j] = 0;
                else
                    obraz->piksele[i][j] = max;
            }
        }
    }

    printf("Dodano szum 'pieprz i sol' z poziomem %d%%\n\n", procent);
}

void sort_9(int temp[9])
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8 - i; j++)
        {
            if (temp[j] > temp[j + 1])
            {
                int tmp = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = tmp;
            }
        }
    }
}

void pgm_filtr_medianowy_3x3(struct PGM* obraz)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int wys = obraz->wysokosc;
    int szer = obraz->szerokosc;

    int** temp_tab = (int**)malloc(wys * sizeof(int*));

    for (int i = 0; i < wys; i++)
    {
        temp_tab[i] = (int*)malloc(szer * sizeof(int));
    }

    int okno[9];

    for (int j = 0; j < szer; j++)
    {
        temp_tab[0][j] = obraz->piksele[0][j];
        temp_tab[wys - 1][j] = obraz->piksele[wys - 1][j];
    }
    for (int i = 0; i < wys; i++)
    {
        temp_tab[i][0] = obraz->piksele[i][0];
        temp_tab[i][szer - 1] = obraz->piksele[i][szer - 1];
    }

    for (int i = 1; i < wys - 1; i++)
    {
        for (int j = 1; j < szer - 1; j++)
        {
            int k = 0;
            for (int x = -1; x <= 1; x++)
            {
                for (int y = -1; y <= 1; y++)
                {
                    okno[k++] = obraz->piksele[i + x][j + y];
                }
            }
            sort_9(okno);
            temp_tab[i][j] = okno[4];
        }
    }

    for (int i = 0; i < wys; i++)
    {
        free(obraz->piksele[i]);
    }
    free(obraz->piksele);

    obraz->piksele = temp_tab;

    printf("Zastosowano filtr medianowy 3x3.\n\n");
}

void pgm_filtr_gauss(struct PGM* obraz)
{
    if (obraz->piksele == NULL)
    {
        printf("Brak wczytanego obrazu\n");
        return;
    }

    int wys = obraz->wysokosc;
    int szer = obraz->szerokosc;

    int** temp_tab = (int**)malloc(wys * sizeof(int*));

    for (int i = 0; i < wys; i++)
    {
        temp_tab[i] = (int*)malloc(szer * sizeof(int));
    }

    for (int j = 0; j < szer; j++)
    {
        temp_tab[0][j] = obraz->piksele[0][j];
        temp_tab[wys - 1][j] = obraz->piksele[wys - 1][j];
    }

    for (int i = 0; i < wys; i++)
    {
        temp_tab[i][0] = obraz->piksele[i][0];
        temp_tab[i][szer - 1] = obraz->piksele[i][szer - 1];
    }

    for (int i = 1; i < wys - 1; i++)
    {
        for (int j = 1; j < szer - 1; j++)
        {
            int suma =
                1 * obraz->piksele[i - 1][j - 1] +
                2 * obraz->piksele[i - 1][j] +
                1 * obraz->piksele[i - 1][j + 1] +

                2 * obraz->piksele[i][j - 1] +
                4 * obraz->piksele[i][j] +
                2 * obraz->piksele[i][j + 1] +

                1 * obraz->piksele[i + 1][j - 1] +
                2 * obraz->piksele[i + 1][j] +
                1 * obraz->piksele[i + 1][j + 1];

            temp_tab[i][j] = suma / 16;
            if (temp_tab[i][j] < 0)
                temp_tab[i][j] = 0;
            if (temp_tab[i][j] > obraz->skala_szarosci)
                temp_tab[i][j] = obraz->skala_szarosci;
        }
    }

    for (int i = 0; i < wys; i++)
    {
        free(obraz->piksele[i]);
    }
    free(obraz->piksele);

    obraz->piksele = temp_tab;

    printf("Zastosowano filtr Gaussa\n\n");
}

int main()
{
    struct PGM obraz = { 0 };
    int wybor;
    char nazwa_pliku[50];

    srand(time(NULL));

    while (1)
    {
        printf("MENU:\n");
        printf("1. Odczytaj obraz\n");
        printf("2. Zapisz obraz\n");
        printf("3. Obroc obraz (90/180/270)\n");
        printf("4. Negatyw\n");
        printf("5. Histogram\n");
        printf("6. Odbicie wzgledem osi poziomej/pionowej\n");
        printf("7. Dodanie szumu\n");
        printf("8. Filtr medianowy\n");
        printf("9. Filtr Gaussa\n");
        printf("10. Wyjscie\n");
        printf("Wybor: ");

        if (scanf("%d", &wybor) != 1)
            break;

        switch (wybor)
        {
        case 1:
        {
            printf("Podaj nazwe pliku do odczytu: ");
            scanf("%s", nazwa_pliku);
            pgm_odczyt(&obraz, nazwa_pliku);
        }break;

        case 2:
        {
            printf("Podaj nazwe pliku do zapisu: ");
            scanf("%s", nazwa_pliku);
            pgm_zapis(&obraz, nazwa_pliku);
        }break;

        case 3:
        {
            int kat;
            printf("Podaj kat obrotu (90, 180, 270): ");
            scanf("%d", &kat);
            pgm_obrot(&obraz, kat);
        }break;

        case 4:
        {
            pgm_negatyw(&obraz);
        }break;

        case 5:
        {
            char csv_nazwa[50];
            printf("Podaj nazwe pliku histogram: ");
            scanf("%49s", csv_nazwa);
            pgm_histogram(&obraz, csv_nazwa);
        }break;

        case 6:
        {
            int opcja;
            printf("Odbicie:\n");
            printf(" 1 - wzgledem osi pionowej\n");
            printf(" 2 - wzgledem osi poziomej\n");
            printf("Wybor: ");
            scanf("%d", &opcja);

            if (opcja == 1)
            {
                pgm_odbicie_wzgledm_osi_pionowej(&obraz);
            }
            else if (opcja == 2)
            {
                pgm_odbicie_wzgledm_osi_poziomej(&obraz);
            }
            else
            {
                printf("Niepoprawna opcja odbicia\n\n");
            }
        }break;

        case 7:
        {
            int procent;
            printf("Podaj poziom zaszumienia w procentach (0-100): ");
            scanf("%d", &procent);
            pgm_szum_pieprz_sol(&obraz, procent);
        }break;

        case 8:
        {
            pgm_filtr_medianowy_3x3(&obraz);
        }break;

        case 9:
        {
            pgm_filtr_gauss(&obraz);
        }break;

        case 10:
        {
            printf("Wyjscie z programu\n");
            pgm_zwolnij(&obraz);
            return 0;
        }

        default:
        {
            printf("Niepoprawny wybor\n\n");
        }break;
        }
    }

    pgm_zwolnij(&obraz);
    return 0;
}
