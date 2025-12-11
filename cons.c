#include <stdio.h>
#include <stdlib.h>

// Включаем заголовочные файлы для всех Laba
#include "alg1.h"
#include "alg2.h" 
#include "alg5.h"

#define MAX_LABAS 5

void run_alg3();
void run_alg4();
int main() {

    printf("Добро пожаловать в консольное приложение.\n");

    while (1) {
        printf("\nВыберите программу для запуска:\n");
        printf("1. Запустить лексический анализ на языке С.\n");
        printf("2. Запустить сортировку массивов с пользовательским вводом.\n"); // Обновленное описание
        printf("3. Запустить удаление уникальных значений линейного списка.\n");
        printf("4. Запустить удаление листьев бинарного двоичного дерева на заданном уровне.\n");
        printf("5. Запустить поиск кратчайшего пути из второй вершины 2 в ореинтированном взвешанном графе.\n");
        printf("0. Выйти\n");
        printf("Ваш выбор: ");

        int choise;
        if (scanf("%d", &choise) != 1) {
            printf("Неверный ввод. Пожалуйста, введите число.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (choise == 0) {
            printf("Выход из приложения.\n");
            break;
        }

        if (choise < 1 || choise > MAX_LABAS) {
            printf("Неверный выбор. Пожалуйста, введите число от 1 до %d или 0 для выхода.\n", MAX_LABAS);
            continue;
        }

        switch (choise) {
            case 1:
                // Здесь просто вызываем вашу новую функцию run_laba1
                printf("Запускаем Laba 1...\n");
                printf("Введите файл для обработки\n");
                char filename[80];
                scanf("%s", filename);
                run_alg1(filename);
                break;
            case 2:
                // Здесь просто вызываем вашу новую функцию run_laba2
                printf("Запускаем Laba 2...\n");
                run_alg2();
                break;
            case 3:
                // Убедитесь, что run_laba3() определена в laba3.c и laba3.h
                // И если у неё есть аргументы/возвращаемые значения, обрабатывайте их как в case 1
                printf("Запускаем Laba 3...\n");
                run_alg3();
                printf("Laba 3 завершена.\n");
                break;
            case 4:
                printf("Запускаем Laba 4...\n");
                run_alg4();
                printf("Laba 4 завершена.\n");
                break;
            case 5:
                printf("Запускаем Laba 5...\n");
                run_alg5();
                printf("Laba 5 завершена.\n");
                break;
            default:
                printf("Неизвестный выбор (эта ошибка не должна возникать).\n");
                break;
        }
    }

    return 0;
}
