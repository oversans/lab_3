#include <stdio.h>
#include <stdlib.h>
#include "head.h"

void sortSimple(int*arr, size_t n)
{
    int i, w;
    i = 0;
    while (i < n - 1)
    {
        if (arr[i] > arr[i + 1])
        {
            w = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = w;
            i = 0;
        } else
        {
            i++;
        }
    }

}