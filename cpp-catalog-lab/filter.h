#pragma once
#include "product.h"

// Возвращает количество отобранных элементов
int filterProducts(
    Product* source, int sourceCount,
    Product** result,
    bool (*criterion)(const Product*)
);

bool isByCategory(const Product* p);   // Промтовары
bool isByPrice(const Product* p);      // цена > 100