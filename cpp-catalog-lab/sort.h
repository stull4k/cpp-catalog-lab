#pragma once
#include "product.h"

typedef int (*CompareFunc)(const Product*, const Product*);
typedef void (*SortFunc)(Product**, int, CompareFunc);

// Методы сортировки
void selectionSort(Product** arr, int n, CompareFunc cmp);
void mergeSort(Product** arr, int n, CompareFunc cmp);

// Критерии сравнения
int compareByQuantityDesc(const Product* a, const Product* b);
int compareByCategoryAndPriceDesc(const Product* a, const Product* b);