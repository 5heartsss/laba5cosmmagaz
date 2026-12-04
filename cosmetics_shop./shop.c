// shop.c - реализация функций из shop.h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shop.h"

void initList(list* shop) {
    shop->items = NULL;
    shop->n = 0;
    shop->capacity = 0;
}

//dinammasiv
void pushList(list* shop, product data) {
    if (shop->n == shop->capacity) {
        int newCapacity;

        if (shop->capacity == 0)
            newCapacity = 2;
        else
            newCapacity = shop->capacity * 2;

        product* temp = (product*)realloc(shop->items, newCapacity * sizeof(product));

        if (!temp) {
            printf("Не хватает памяти.\n");
            return;
        }

        shop->items = temp;
        shop->capacity = newCapacity;
    }

    shop->items[shop->n] = data;
    shop->n++;
}

int lenghtList(list* shop) {
    return shop->n;
}

product* getList(list* shop, int index) {
    if (index < 0 || index >= shop->n)
        return NULL;

    return &shop->items[index];
}

int eraseList(list* shop, int index) {
    if (index < 0 || index >= shop->n)
        return 0;

    for (int i = index; i < shop->n - 1; i++) {
        shop->items[i] = shop->items[i + 1];
    }

    shop->n--;
    return 1;
}

void clearList(list* shop) {
    free(shop->items);
    shop->items = NULL;
    shop->n = 0;
    shop->capacity = 0;
}

int loadList(list* shop, const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        return 0;
    }

    char line[512];

    while (fgets(line, sizeof(line), f)) {
        product p;
        int ok = sscanf(line, "%99[^;];%59[^;];%d;%lf;%d",
                        p.name, p.brand, &p.expiry_year, &p.price, &p.quantity);

        if (ok == 5) {
            pushList(shop, p);
        }
    }

    fclose(f);
    return 1;
}

int saveList(list* shop, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        return 0;
    }

    for (int i = 0; i < shop->n; i++) {
        product* current = &shop->items[i];

        fprintf(f, "%s;%s;%d;%.2f;%d\n", current->name, current->brand,
                current->expiry_year, current->price, current->quantity);
    }

    fclose(f);
    return 1;
}

void printProduct(product* p, int number) {
    printf("%d. \"%s\", бренд %s, годен до %d, %.2f руб., %d шт.\n",
           number, p->name, p->brand, p->expiry_year, p->price, p->quantity);
}

void printList(list* shop) {
    if (shop->n == 0) {
        printf("База пуста.\n");
        return;
    }

    printf("\n--- Список товаров ---\n");

    for (int i = 0; i < shop->n; i++) {
        printProduct(&shop->items[i], i + 1);
    }
}

void searchBrand(list* shop, const char* text) {
    int found = 0;

    for (int i = 0; i < shop->n; i++) {
        if (strstr(shop->items[i].brand, text)) {
            printProduct(&shop->items[i], i + 1);
            found++;
        }
    }

    if (found == 0) printf("Ничего не найдено.\n");
}

void searchPrice(list* shop, double min, double max) {
    int found = 0;

    for (int i = 0; i < shop->n; i++) {
        if (shop->items[i].price >= min && shop->items[i].price <= max) {
            printProduct(&shop->items[i], i + 1);
            found++;
        }
    }

    if (found == 0) printf("Ничего не найдено.\n");
}

void readLine(const char* prompt, char* buf, int size) {
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) {
        buf[0] = '\0';
        return;
    }

    buf[strcspn(buf, "\n")] = '\0';

    for (int i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == ';') buf[i] = ',';
    }
}

int readInt(const char* prompt) {
    char line[64];
    int value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d", &value) == 1) return value;
        printf("Нужно ввести целое число.\n");
    }
}

double readDouble(const char* prompt) {
    char line[64];
    double value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%lf", &value) == 1) return value;
        printf("Нужно ввести число.\n");
    }
}

product readProduct(void) {
    product p;
    memset(&p, 0, sizeof(p));
    editProduct(&p);
    return p;
}

void editProduct(product* p) {
    readLine("Название: ", p->name, NAME_LEN);
    readLine("Бренд: ", p->brand, BRAND_LEN);
    p->expiry_year = readInt("Годен до (год): ");
    p->price = readDouble("Цена: ");
    p->quantity = readInt("Количество: ");
}
