#include <iostream>
#include <cstdio>
#include "file_reader.h"
#include "filter.h"

void printProduct(const Product* p) {
    // Perevod: Tsena | Kol-vo | Kategoriya | Nazvanie
    printf("Tsena: %.2f | Kol-vo: %d | Kategoriya: %s | Nazvanie: %s\n",
        p->price, p->quantity, p->category, p->name);
}

void printFiltered(Product* products, int count, bool (*criterion)(const Product*)) {
    Product* result[MAX_LINES];
    int n = filterProducts(products, count, result, criterion);
    if (n == 0) {
        std::cout << "Nichigo ne naydeno." << std::endl; // Ничего не найдено
        return;
    }
    for (int i = 0; i < n; i++) printProduct(result[i]);
}

int main() {
    std::cout << "Variant 10. Katalog tovarov." << std::endl; // Вариант 10. Каталог товаров
    std::cout << "Avtor: Matvei Sudnichenko" << std::endl;          // Автор: Иван Иванов

    Product products[MAX_LINES];
    int count = readProducts("../main-project/data.txt", products);
    std::cout << "Zagruzheno zapisey: " << count << std::endl; // Загружено записей

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== MENU ===" << std::endl;
        std::cout << "1. Pokazat' vse tovary" << std::endl;               // Показать все товары
        std::cout << "2. Fil'tr: kategoriya 'Promtovary'" << std::endl;   // Фильтр: категория «Промтовары»
        std::cout << "3. Fil'tr: stoimost' vyshe 100 rub." << std::endl;  // Фильтр: стоимость выше 100 руб
        std::cout << "0. Vykhod" << std::endl;                            // Выход
        std::cout << "Vybor: ";                                           // Выбор
        std::cin >> choice;

        if (choice == 1) {
            for (int i = 0; i < count; i++) printProduct(&products[i]);
        }
        else if (choice == 2) {
            printFiltered(products, count, isByCategory);
        }
        else if (choice == 3) {
            printFiltered(products, count, isByPrice);
        }
    }

    return 0;
}