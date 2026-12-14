#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shop.h"

void initList(list* shop) {
    shop->first = NULL;
    shop->last = NULL;
    shop->n = 0;
}

void pushList(list* shop, product data) {
    product* newItem = (product*)calloc(1, sizeof(product));
    if (!newItem) {
        printf("Не хватает памяти.\n");
        return;
    }
    *newItem = data;
    newItem->next = NULL;

    if (!shop->first) {             
        shop->first = newItem;
        shop->last = newItem;
    } else {                        
        shop->last->next = newItem;
        shop->last = newItem;
    }
    shop->n++;
}

int lenghtList(list* shop) {
    int n = 0;
    product* current = shop->first;
    while (current) {
        current = current->next;
        n++;
    }
    return n;
}

product* getList(list* shop, int index) {
    if (index < 0 || index > shop->n - 1)
        return NULL;

    product* current = shop->first;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}

int eraseList(list* shop, int index) {
    if (index < 0 || index > shop->n - 1)
        return 0;                   

    if (index == 0) {               
        product* temp = shop->first;
        shop->first = temp->next;
        if (shop->first == NULL)    
            shop->last = NULL;
        free(temp);
        shop->n--;
        return 1;
    }

    product* prev = getList(shop, index - 1);
    product* current = prev->next;
    prev->next = current->next;
    if (current == shop->last)
        shop->last = prev;
    shop->n--;
    free(current);
    return 1;
}

void clearList(list* shop) {
    product* current = shop->first;
    while (current) {
        product* temp = current->next;
        free(current);
        current = temp;
    }
    initList(shop);
}

int loadList(list* shop, const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        return 0;   
    }

    char line[512];
    while (fgets(line, sizeof(line), f)) {
        product p;

    	char *name = strtok(line, ";");
    	char *brand = strtok(NULL, ";");
    	char *year = strtok(NULL, ";");
    	char *price = strtok(NULL, ";");
    	char *quantity = strtok(NULL, ";\n");

    	if (name != NULL && brand != NULL && year != NULL &&
        	price != NULL && quantity != NULL) {

        	snprintf(p.name, sizeof(p.name), "%s", name);
        	snprintf(p.brand, sizeof(p.brand), "%s", brand);

        	int ok = sscanf(year, "%d", &p.expiry_year) == 1 &&
                 	sscanf(price, "%lf", &p.price) == 1 &&
                 	sscanf(quantity, "%d", &p.quantity) == 1;
        if (ok) {
            pushList(shop, p);
        }
    }
    }
    fclose(f);
    return 1;
}

int saveList(list* shop, const char* filename) {
    FILE* f = fopen(filename, "w");   /* "w" - файл перезаписывается */
    if (!f) {
        return 0;
    }
    product* current = shop->first;
    while (current) {
        fprintf(f, "%s;%s;%d;%.2f;%d\n", current->name, current->brand,
                current->expiry_year, current->price, current->quantity);
        current = current->next;
    }
    fclose(f);
    return 1;
}

/* ================= ВЫВОД И ПОИСК ================= */

void printProduct(product* p, int number) {
    printf("%d. \"%s\", бренд %s, годен до %d, %.2f руб., %d шт.\n",
           number, p->name, p->brand, p->expiry_year, p->price, p->quantity);
}

void printList(list* shop) {
    if (!shop->first) {
        printf("База пуста.\n");
        return;
    }
    printf("\n--- Список товаров ---\n");
    product* current = shop->first;
    int number = 1;                 /* людям удобнее нумерация с 1 */
    while (current) {
        printProduct(current, number);
        current = current->next;
        number++;
    }
}

/* Поиск 1: бренд содержит введённый текст */
void searchBrand(list* shop, const char* text) {
    int found = 0, number = 1;
    product* current = shop->first;
    while (current) {
        if (strstr(current->brand, text)) {     /* strstr - ищет подстроку */
            printProduct(current, number);
            found++;
        }
        current = current->next;
        number++;
    }
    if (found == 0) printf("Ничего не найдено.\n");
}

/* Поиск 2: цена в диапазоне [min; max] */
void searchPrice(list* shop, double min, double max) {
    int found = 0, number = 1;
    product* current = shop->first;
    while (current) {
        if (current->price >= min && current->price <= max) {
            printProduct(current, number);
            found++;
        }
        current = current->next;
        number++;
    }
    if (found == 0) printf("Ничего не найдено.\n");
}

/* ================= ВВОД ОТ ПОЛЬЗОВАТЕЛЯ ================= */

void readLine(const char* prompt, char* buf, int size) {
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';     /* убираем символ Enter в конце */
    /* ';' - разделитель в файле, поэтому заменяем его на запятую */
    for (int i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == ';') buf[i] = ',';
    }
}

int readInt(const char* prompt) {
    char line[64];
    int value;
    while (1) {     /* повторяем, пока не введут число */
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d", &value) == 1) return value;
        printf("Ошибка: нужно ввести целое число.\n");
    }
}

double readDouble(const char* prompt) {
    char line[64];
    double value;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%lf", &value) == 1) return value;
        printf("Ошибка: нужно ввести число.\n");
    }
}

product readProduct(void) {
    product p;
    memset(&p, 0, sizeof(p));
    editProduct(&p);
    return p;
}

/* Спрашиваем все поля и записываем их в товар.
 * Поле next не трогаем, иначе потеряем связь со следующим элементом! */
void editProduct(product* p) {
    readLine("Название: ", p->name, NAME_LEN);
    readLine("Бренд: ", p->brand, BRAND_LEN);
    p->expiry_year = readInt("Годен до (год): ");
    p->price = readDouble("Цена: ");
    p->quantity = readInt("Количество: ");
}
