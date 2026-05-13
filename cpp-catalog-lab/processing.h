#pragma once
#include "product.h"

// функция принимает массив товаров, их количество и название категории
// возвращает сумму цен (double)
double calculateCategoryTotal(Product* products, int count, const char* category);