#include <iostream>
#include <cstdio>
#include "file_reader.h"
#include "filter.h"
#include "sort.h" // Добавлено включение заголовка сортировки

void printProduct(const Product* p) {
    // Perevod: Tsena | Kol-vo | Kategoriya | Nazvanie
    printf("Tsena: %.2f | Kol-vo: %d | Kategoriya: %s | Nazvanie: %s\n",
        p->price, p->quantity, p->category, p->name);
}

void printFiltered(Product* products, int count, bool (*criterion)(const Product*)) {
    Product* result[MAX_LINES];
    int n = filterProducts(products, count, result, criterion);
    if (n == 0) {
        std::cout << "Nichigo ne naydeno." << std::endl;
        return;
    }
    for (int i = 0; i < n; i++) printProduct(result[i]);
}

int main() {
    std::cout << "Variant 10. Katalog tovarov." << std::endl;
    std::cout << "Avtor: Matvei Sudnichenko" << std::endl;

    Product products[MAX_LINES];
    int count = readProducts("../main-project/data.txt", products);
    std::cout << "Zagruzheno zapisey: " << count << std::endl;

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== MENU ===" << std::endl;
        std::cout << "1. Pokazat' vse tovary" << std::endl;
        std::cout << "2. Fil'tr: kategoriya 'Promtovary'" << std::endl;
        std::cout << "3. Fil'tr: stoimost' vyshe 100 rub." << std::endl;
        std::cout << "4. Sortirovka dannykh" << std::endl; // Пункт меню для сортировки
        std::cout << "0. Vykhod" << std::endl;
        std::cout << "Vybor: ";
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
        else if (choice == 4) {
            // Massiv ukazateley na vse tovary
            Product* arr[MAX_LINES];
            for (int i = 0; i < count; i++) arr[i] = &products[i];

            // Vybor metoda sortirovki
            SortFunc sortFuncs[] = { selectionSort, mergeSort };
            std::cout << "Metod sortirovki:" << std::endl;
            std::cout << "1. Selection sort" << std::endl;
            std::cout << "2. Merge sort" << std::endl;
            std::cout << "Vybor: ";
            int sm; std::cin >> sm;
            if (sm < 1 || sm > 2) {
                std::cout << "Nevernyy vybor." << std::endl;
                continue;
            }

            // Vybor kriteriya sravneniya
            CompareFunc cmpFuncs[] = { compareByQuantityDesc, compareByCategoryAndPriceDesc };
            std::cout << "Kriteriy sortirovki:" << std::endl;
            std::cout << "1. Po ubyvaniyu kolichestva" << std::endl;
            std::cout << "2. Po kategorii (vozr.) i stoimosti (ubyv.)" << std::endl;
            std::cout << "Vybor: ";
            int cm; std::cin >> cm;
            if (cm < 1 || cm > 2) {
                std::cout << "Nevernyy vybor." << std::endl;
                continue;
            }

            // Vyzov funktsii sortirovki po ukazatelyu
            sortFuncs[sm - 1](arr, count, cmpFuncs[cm - 1]);

            std::cout << "Rezul'tat sortirovki:" << std::endl;
            for (int i = 0; i < count; i++) printProduct(arr[i]);
        }
    }

    return 0;
}