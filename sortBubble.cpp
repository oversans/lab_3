#include <stdio.h>
#include <stdlib.h>
#include "head.h"

void sortBubble(int*arr, size_t n)
{
    int i, w, j;
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j > 0; j--)
        {
            if (arr[j - 1] > arr[j])
            {
                w = arr[j - 1];
                arr[j - 1] = arr[j];
                arr[j] = w;
            }
            else
            {
                break;
            }
        }
    }

}