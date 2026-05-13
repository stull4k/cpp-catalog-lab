#include "processing.h"
#include <cstring>

double calculateCategoryTotal(Product* products, int count, const char* category) {
    if (products == nullptr || count <= 0) return 0.0;//проверка на пустоту
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].category, category) == 0) {//сравнение строк
            sum += products[i].price;
        }
    }
    return sum;
}