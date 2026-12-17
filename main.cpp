#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <locale.h>
#include <windows.h>
#include "head.h"

//using namespace std;
enum TypeOderData
{
    ODERUP,   // по возрастанию
    ODERDOWN, // по убыванию
    RANDOM    // случайный
};

struct DataSort
{
    char nameSort[100]; // Название сортировки
    TypeOderData type;  // Тип заполнения
    size_t size;           // размер массива
    double time;        // время работы сортировки
};

DataSort InfoTab[100];
int oderIX[100] = { 0 };

void SortInfoTab(DataSort* tab, int* masIX, size_t size, int field)
{
    /* Инициализация индексов */
    for (int i = 0; i < size; i++)
        masIX[i] = i;

    /* Сортировка индексов методом пузырька */
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {


            switch (field)
            {
            case 1: /* По названию сортировки */
                if (strcmp(tab[masIX[j]].nameSort, tab[masIX[j + 1]].nameSort) > 0)
                {
                    int temp = masIX[j];
                    masIX[j] = masIX[j + 1];
                    masIX[j + 1] = temp;
                }

                break;

            case 2: /* По типу заполнения */
                if (tab[masIX[j]].type > tab[masIX[j + 1]].type)
                {
                    int temp = masIX[j];
                    masIX[j] = masIX[j + 1];
                    masIX[j + 1] = temp;
                }
                break;

            case 3: /* По размеру массива */
                if (tab[masIX[j]].size > tab[masIX[j + 1]].size)
                {
                    int temp = masIX[j];
                    masIX[j] = masIX[j + 1];
                    masIX[j + 1] = temp;
                }
                break;

            case 4: /* По времени работы */
                if (tab[masIX[j]].time > tab[masIX[j + 1]].time)
                {
                    int temp = masIX[j];
                    masIX[j] = masIX[j + 1];
                    masIX[j + 1] = temp;
                }
                break;

            default:
                break;
            }


        }
    }
}

void PrintInfoTable(DataSort* tab, int* masIX, size_t size)
{
    const char* typeNames[] = { "По возрастанию", "По убыванию", "Случайный" };

    printf("\n================================================================================\n");
    printf("| %-3s | %-25s | %-14s | %-6s | %-15s |\n",
           "№", "Название сортировки", "Тип заполнения", "Размер", "Время (мс)");
    printf("================================================================================\n");

    for (int i = 0; i < size; i++)
    {
        int idx = masIX[i];
        printf("| %-3d | %-25s | %-14s | %-6d | %-15.4f |\n",
               i + 1,
               tab[idx].nameSort,
               typeNames[tab[idx].type],
               tab[idx].size,
               tab[idx].time);
    }
    printf("================================================================================\n");
}

int main()
{
    size_t n;
    int rangeA;
    int rangeB;
    int field;

    SetConsoleOutputCP(CP_UTF8);  // вывод — в UTF-8
    SetConsoleCP(CP_UTF8);

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    printf("Введите размер массива: ");
    int check = scanf("%zu", &n);
    if (check != 1 || n <= 0)
    {
        printf("Ошибка");
        return 0;
    }
    printf("Введите макс и мин значение: ");
    check = scanf("%d%d", &rangeA, &rangeB);
    if (check != 2 || rangeA >= rangeB)
    {
        printf("Ошибка");
        return 0;
    }
    printf("Введите критерий сортировки 1 - Название сортировки, 2 - Тип заполнения, 3 - размер массива, 4 - время работы сортировки: ");
    check = scanf("%d", &field);
    if (check != 1 || field < 1 || field > 4)
    {
        printf("Ошибка");
        return 0;
    }



    void (*sortFuncs[])(int*, size_t) = {
        sortSimple,
        sortBubble,
        sortInsert,
        sortSelect,
        MergeSort
    };

    const char* sortNames[] = {
        "Простейшая сортировка",
        "Обменная сортировка",
        "Сортировка вставками",
        "Сортировка выбором",
        "Сортировка слиянием"
    };

    const int NUM_SORTS = 5;
    const int NUM_TYPES = 3;

    TypeOderData types[] = { ODERUP, ODERDOWN, RANDOM };

    int tableIndex = 0;

    /* --- Тестирование всех сортировок на всех типах данных --- */
    for (int s = 0; s < NUM_SORTS; s++)
    {
        for (int t = 0; t < NUM_TYPES; t++)
        {
            /* Создание массива */
            int* arr = massCreate(n, rangeA, rangeB, types[t]);
            if (arr == NULL)
            {
                printf("Ошибка выделения памяти!\n");
                return 1;
            }

            /* Замер времени */
            clock_t start = clock();
            sortFuncs[s](arr, n);
            clock_t end = clock();

            double timeMs = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

            /* Заполнение информационной таблицы */
            strcpy(InfoTab[tableIndex].nameSort, sortNames[s]);
            InfoTab[tableIndex].type = types[t];
            InfoTab[tableIndex].size = n;
            InfoTab[tableIndex].time = timeMs;
            tableIndex++;

            /* Освобождение памяти */
            free(arr);
        }
    }

    /* --- Сортировка и вывод таблицы --- */
    SortInfoTab(InfoTab, oderIX, tableIndex, field);
    PrintInfoTable(InfoTab, oderIX, tableIndex);

    return 0;


}
