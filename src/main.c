#define _CRT_SECURE_NO_WARNINGS
#include "arrays.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#include <locale.h>
#endif

int main(void)
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_CTYPE, "RUS");
#endif

    int* ptr_array = NULL;
    int size = 0;
    int choice = -1;

    printf("Мини-проект \"Arrays\" — работа с динамическим массивом (вариант 10)\n");
    printf("Задание: найти первое число-палиндром и собрать через realloc\n");
    printf("все элементы от него до конца, умножая каждое число на 10.\n");

    do {
        printf("\nМеню операций:\n");
        printf("1. Создать и заполнить динамический массив\n");
        printf("2. Вывести текущий массив\n");
        printf("3. Сформировать новый массив с первого палиндрома (x10)\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Завершение работы.\n");
            break;
        }

        if (choice == 1) {
            int new_size = 0;
            printf("Введите размер массива (от 1 до 100000): ");
            if (scanf("%d", &new_size) != 1 || new_size <= 0 || new_size > 100000) {
                printf("Некорректный размер массива.\n");
                continue;
            }

            int* new_arr = malloc((size_t)new_size * sizeof(*new_arr));
            if (new_arr == NULL) {
                printf("Ошибка выделения памяти.\n");
                continue;
            }

            printf("Введите %d целых чисел:\n", new_size);
            int input_ok = 1;
            for (int i = 0; i < new_size; i++) {
                printf("a[%d] = ", i);
                if (scanf("%d", &new_arr[i]) != 1) {
                    printf("Ошибка ввода элемента.\n");
                    input_ok = 0;
                    break;
                }
            }

            if (!input_ok) {
                free(new_arr);
                continue;
            }

            free(ptr_array);
            ptr_array = new_arr;
            size = new_size;

            printf("\nСозданный массив (размер %d):\n", size);
            put_elements(ptr_array, size);
        }
        else if (choice == 2) {
            if (ptr_array == NULL || size <= 0) {
                printf("Массив не создан или пуст.\n");
                continue;
            }
            printf("\nТекущий массив (размер %d):\n", size);
            put_elements(ptr_array, size);
        }
        else if (choice == 3) {
            if (ptr_array == NULL || size <= 0) {
                printf("Массив не создан или пуст.\n");
                continue;
            }

            int res_size = 0;
            int* res_array = slice_from_first_palindrome_x10(ptr_array, size, &res_size);

            if (res_array == NULL || res_size == 0) {
                printf("Числа-палиндромы не найдены (возвращено NULL, размер 0).\n");
            }
            else {
                printf("\nНовый динамический массив (размер %d):\n", res_size);
                put_elements(res_array, res_size);
                free(res_array);
                res_array = NULL;
            }
        }
        else if (choice == 0) {
            printf("Освобождение памяти и завершение работы программы.\n");
        }
        else {
            printf("Неверный пункт меню.\n");
        }
    } while (choice != 0);

    free(ptr_array);
    ptr_array = NULL;
    return 0;
}