#ifndef HEAD_H
#define HEAD_H
#include <stdlib.h>

int* massCreate(size_t n, int rangeA, int rangeB, int typeArray);
void sortSimple(int*data, size_t n);
void sortBubble(int*data, size_t n);
void sortInsert(int*data, size_t n);
void sortSelect(int*data, size_t n);
void MergeSort(int* sortData, size_t size);



#endif // HEAD_H
