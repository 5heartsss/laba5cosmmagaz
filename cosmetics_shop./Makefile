CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# итоговая программа собирается из двух объектных файлов
shop_app: main.o shop.o
	$(CC) $(CFLAGS) -o shop_app main.o shop.o

main.o: main.c shop.h
	$(CC) $(CFLAGS) -c main.c

shop.o: shop.c shop.h
	$(CC) $(CFLAGS) -c shop.c

# make clean - удалить результаты сборки
clean:
	rm -f *.o shop_app

.PHONY: clean
