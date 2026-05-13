#define _CRT_SECURE_NO_WARNINGS
#include "file_reader.h"
#include <cstdio>
#include <cstring>

int readProducts(const char* filename, Product* products) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Error: ne udalos otkrit file %s\n", filename);
        return 0;
    }

    int count = 0;
    char line[MAX_STRING_LENGTH];

    while (count < MAX_LINES && fgets(line, sizeof(line), f)) {
        // убираем символ новой строки
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';

        Product& p = products[count];

        // читаем стоимость и количество
        int parsed = sscanf(line, "%lf %d", &p.price, &p.quantity);
        if (parsed != 2) continue;

        // находим начало категории (пропускаем 2 поля)
        char* pos = line;
        int spaces = 0;
        while (*pos && spaces < 2) {
            if (*pos == ' ') spaces++;
            pos++;
        }

        // читаем категорию (до пробела)
        char* catStart = pos;
        char* nameStart = pos;
        while (*nameStart && *nameStart != ' ') nameStart++;
        if (*nameStart == ' ') {
            int catLen = nameStart - catStart;
            strncpy(p.category, catStart, catLen);
            p.category[catLen] = '\0';
            nameStart++; // пропускаем пробел
        }

        // остаток строки — название
        strcpy(p.name, nameStart);

        count++;
    }

    fclose(f);
    return count;
}