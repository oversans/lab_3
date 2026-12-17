#include <stdio.h>
#include <stdlib.h>
#include "head.h"

void sortSelect(int*arr, size_t n)
{
    int i, w, max, j;
    for (i = n - 1; i > 0; i--)
    {
        max = 0;
        for (j = 1; j <= i; j++)
        {
            if (arr[j] > arr[max])
            {
                max = j;
            }
        }
        if (max != i)
        {
            w = arr[max];
            arr[max] = arr[i];
            arr[i] = w;
        }
    }

}