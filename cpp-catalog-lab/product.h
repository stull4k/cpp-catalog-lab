#pragma once
#include "constants.h"

struct Product {
    double price;       // стоимость
    int quantity;       // количество
    char category[MAX_STRING_LENGTH]; // категория (без пробелов)
    char name[MAX_STRING_LENGTH];     // название (может содержать пробелы)
};