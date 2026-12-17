#include <stdio.h>
#include <stdlib.h>
#include "head.h"

void sortInsert(int*arr, size_t n)
{
    int i, w, j;
    for (i = 1; i < n; i++)
    {
        w = arr[i];
        j = i - 1;

        while (j >= 0)
        {
            if (arr[j] > w)
            {
                arr[j + 1] = arr[j];
                j--;
            } else
            {
                break;
            }
        }
        arr[j + 1] = w;
    }

}