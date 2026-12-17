#include <stdlib.h>
#include <stdio.h>
#include "head.h"

static void merge(int *arr, int *mass, int z, int x, int c)
{
    int i = z;
    int j = x + 1;
    int k = z;

    while (i <= x && j <= c)
    {
        if (arr[i] <= arr[j])
        {
            mass[k] = arr[i];
            i++;
        }
        else
        {
            mass[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= x) { mass[k] = arr[i]; i++; k++; }
    while (j <= c) { mass[k] = arr[j]; j++; k++; }
}

/* Рекурсивная функция сортировки слиянием */
static void sortMerge(int *arr, int *mass, int l, int r)
{
    if (l >= r)
        return;

    int c = (l + r) / 2;
    sortMerge(arr, mass, l, c);
    sortMerge(arr, mass, c + 1, r);
    merge(arr, mass, l, c, r);

    for (int i = l; i <= r; i++)
        arr[i] = mass[i];
}

/* Обёртка с требуемой сигнатурой */
void MergeSort(int* sortData, size_t size)
{
    if (size <= 1)
        return;

    int* mass = (int*)malloc(size * sizeof(int));
    if (mass == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }

    sortMerge(sortData, mass, 0, (int)size - 1);
    free(mass);
}
