#include "filter.h"
#include <cstring>

int filterProducts(Product* source, int sourceCount,
    Product** result, bool (*criterion)(const Product*)) {
    int count = 0;
    for (int i = 0; i < sourceCount; i++) {
        if (criterion(&source[i])) {
            result[count++] = &source[i];
        }
    }
    return count;
}

bool isByCategory(const Product* p) {
    return strcmp(p->category, "Промтовары") == 0;
}

bool isByPrice(const Product* p) {
    return p->price > 100.0;
}