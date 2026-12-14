#include <stdio.h>
#include "shop.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define DB_FILE "products.txt"

static void showMenu(void) {
    printf("\nМагазин косметики\n");
    printf("1. Вывести все товары\n");
    printf("2. Поиск по бренду\n");
    printf("3. Поиск по цене\n");
    printf("4. Добавить товар\n");
    printf("5. Удалить товар\n");
    printf("6. Редактировать товар\n");
    printf("0. Выход\n");
}

int main(void) {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    list shop;
    initList(&shop);

    if (loadList(&shop, DB_FILE)) {
        printf("Загружено товаров: %d\n", shop.n);
    } else {
        printf("Файл %s не найден, начинаем с пустой базы.\n", DB_FILE);
    }

    int running = 1;
    while (running) {
        showMenu();
        int choice = readInt("Введите номер: ");

        switch (choice) {
        case 1:
            printList(&shop);
            break;

        case 2: {
            char text[BRAND_LEN];
            readLine("Введите бренд (или часть названия): ", text, BRAND_LEN);
            searchBrand(&shop, text);
            break;
        }

        case 3: {
            double min = readDouble("Цена от: ");
            double max = readDouble("Цена до: ");
            searchPrice(&shop, min, max);
            break;
        }

        case 4: {
            product p = readProduct();
            pushList(&shop, p);
            saveList(&shop, DB_FILE);
            printf("Товар добавлен.\n");
            break;
        }

        case 5:
            printList(&shop);
            if (shop.n > 0) {
                int number = readInt("Номер товара для удаления: ");
                if (eraseList(&shop, number - 1)) {
                    saveList(&shop, DB_FILE);
                    printf("Товар удалён.\n");
                } else {
                    printf("Нет товара с таким номером.\n");
                }
            }
            break;

        case 6:
            printList(&shop);
            if (shop.n > 0) {
                int number = readInt("Номер товара для редактирования: ");
                product* p = getList(&shop, number - 1);
                if (p) {
                    printf("Введите новые данные:\n");
                    editProduct(p);
                    saveList(&shop, DB_FILE);
                    printf("Товар изменён.\n");
                } else {
                    printf("Нет товара с таким номером.\n");
                }
            }
            break;

        case 0:
            running = 0;
            break;

        default:
            printf("Нет такого пункта меню.\n");
        }
    }

    clearList(&shop);
    return 0;
}
