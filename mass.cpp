#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "head.h"

enum TypeOderData
{
    ODERUP,   // по возрастанию
    ODERDOWN, // по убыванию
    RANDOM    // случайный
};

int* massCreate(size_t n, int rangeA, int rangeB, int typeArray)
{
    srand(time(NULL));
    int *arr = (int*) malloc(n *sizeof(int));

    if (arr == NULL)
    {
        return NULL;
    }
    if (typeArray == ODERUP)
    {

        for (int i = 0; i < n; i++)
        {
            if (n > 1 && rangeB > rangeA)
                arr[i] = rangeA + (rangeB - rangeA) * i / (n - 1);
            else
                arr[i] = rangeA;
        }
    }
    else if (typeArray == ODERDOWN)
    {

        for (int i = 0; i < n; i++)
        {
            if (n > 1 && rangeB > rangeA)
                arr[i] = rangeB - (rangeB - rangeA) * i / (n - 1);
            else
                arr[i] = rangeB;
        }
    }
    else
    {

        srand((unsigned)time(NULL));
        for (int i = 0; i < n; i++)
        {
            arr[i] = rangeA + rand() % (rangeB - rangeA + 1);
        }
    }

    return arr;
}