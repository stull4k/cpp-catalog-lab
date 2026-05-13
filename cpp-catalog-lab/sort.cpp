#include "sort.h"
#include <cstring>
#include <cstdlib>

// --- Selection Sort ---
void selectionSort(Product** arr, int n, CompareFunc cmp) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (cmp(arr[j], arr[minIdx]) < 0)
                minIdx = j;
        }
        if (minIdx != i) {
            Product* tmp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = tmp;
        }
    }
}

// --- Merge Sort ---
static void merge(Product** arr, int l, int m, int r, CompareFunc cmp) {
    int n1 = m - l + 1, n2 = r - m;
    Product** L = new Product * [n1];
    Product** R = new Product * [n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int i = 0; i < n2; i++) R[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        arr[k++] = (cmp(L[i], R[j]) <= 0) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

static void mergeSortHelper(Product** arr, int l, int r, CompareFunc cmp) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSortHelper(arr, l, m, cmp);
        mergeSortHelper(arr, m + 1, r, cmp);
        merge(arr, l, m, r, cmp);
    }
}

void mergeSort(Product** arr, int n, CompareFunc cmp) {
    if (n > 1) mergeSortHelper(arr, 0, n - 1, cmp);
}

// ---  ритерии сравнени€ ---

// ѕо убыванию количества
int compareByQuantityDesc(const Product* a, const Product* b) {
    return b->quantity - a->quantity;
}

// ѕо возрастанию категории, затем по убыванию стоимости
int compareByCategoryAndPriceDesc(const Product* a, const Product* b) {
    int cmp = strcmp(a->category, b->category);
    if (cmp != 0) return cmp;
    // одна категори€ Ч сортируем по убыванию цены
    if (b->price > a->price) return 1;
    if (b->price < a->price) return -1;
    return 0;
}