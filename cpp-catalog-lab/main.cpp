#include <iostream>
#include <cstdio>
#include "windows.h"
#include "file_reader.h"
#include "filter.h"
#include "sort.h"

void printProduct(const Product* p) {
    printf("Цена: %.2f | Коли-во: %d | Категория: %s | Название: %s\n",
        p->price, p->quantity, p->category, p->name);
}

void printFiltered(Product* products, int count, bool (*criterion)(const Product*)) {
    Product* result[MAX_LINES];
    int n = filterProducts(products, count, result, criterion);
    if (n == 0) {
        std::cout << "Ничего не найдено." << std::endl;
        return;
    }
    for (int i = 0; i < n; i++) printProduct(result[i]);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::cout << "Вариант 10. Каталог Товаров." << std::endl;
    std::cout << "Автор: Matvei Sudnichenko" << std::endl;

    Product products[MAX_LINES];
    int count = readProducts("data.txt", products);
    std::cout << "Загружено записей: " << count << std::endl;

    int choice = -1;
    while (choice != 0) {
        std::cout << "\nМЕНЮ" << std::endl;
        std::cout << "1. Показать все товары" << std::endl;
        std::cout << "2. Фильтр: категория промтовары" << std::endl;
        std::cout << "3. Фильтр: Стоимость выше 100р" << std::endl;
        std::cout << "4. Сортировка данных" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выбор: ";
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
            //массив указателей на все товары
            Product* arr[MAX_LINES];
            for (int i = 0; i < count; i++) arr[i] = &products[i];

            SortFunc sortFuncs[] = { selectionSort, mergeSort };
            std::cout << "Метод сортировки" << std::endl;
            std::cout << "1. Selection sort" << std::endl;
            std::cout << "2. Merge sort" << std::endl;
            std::cout << "Выбор: ";
            int sm; std::cin >> sm;
            if (sm < 1 || sm > 2) {
                std::cout << "Неверный выбор." << std::endl;
                continue;
            }

            CompareFunc cmpFuncs[] = { compareByQuantityDesc, compareByCategoryAndPriceDesc };
            std::cout << "Критерий сортировки:" << std::endl;
            std::cout << "1. По убыванию количества" << std::endl;
            std::cout << "2. По категории (возр.) и стоимости (убыв.)" << std::endl;
            std::cout << "Выбор: ";
            int cm; std::cin >> cm;
            if (cm < 1 || cm > 2) {
                std::cout << "Неверный выбор." << std::endl;
                continue;
            }

            // вызов функции сортировки по укзаателю
            sortFuncs[sm - 1](arr, count, cmpFuncs[cm - 1]);

            std::cout << "Результат сортировки:" << std::endl;
            for (int i = 0; i < count; i++) printProduct(arr[i]);
        }
    }

    return 0;
}