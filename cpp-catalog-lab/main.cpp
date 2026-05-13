#include <iostream>
#include "file_reader.h"

int main() {
    std::cout << "Variant 10. Katalog Tovarov." << std::endl;
    std::cout << "Author: Matvei Sudnichenko" << std::endl;

    Product products[MAX_LINES];
    int count = readProducts("../main-project/data.txt", products);

    std::cout << "Zagruzheno zapisei: " << count << std::endl;

    for (int i = 0; i < count; i++) {
        printf("%.2f | %d | %s | %s\n",
            products[i].price,
            products[i].quantity,
            products[i].category,
            products[i].name);
    }

    return 0;
}