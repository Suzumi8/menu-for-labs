#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "alg2.h"

void bubble (int M[], int N){
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N-1; j++) {
          if (M[j] > M[j + 1]) {
            int b = M[j]; 
            M[j] = M[j + 1];
            M[j + 1] = b; 
          }
        }
    }
}

void choice(int M[], int N){
    for (int i = 0; i < N-1; i++){
        int ind = i;
        for (int j = i+1; j < N; j++){
            if (M[j]<M[ind]){
                ind = j;
            }
        }
        if (ind != i) {
            int b = M[i];
            M[i] = M[ind];
            M[ind] = b;
        }
    }
}

void run_alg2(){
    FILE *file;
    int num;
    int N;
    int S;
    printf("Выберите метод сортировки: пузырьковая(Напишите 1) или выбором(Напишите 2):");
    scanf("%d", &num);

    printf("Задайте длину массива:");
    scanf("%d", &N);
    int *M = (int *)malloc(N * sizeof(int));
    if (M == NULL) {
        printf("Ошибка выделения памяти!\n");
        return;
    }
    printf("Выберите способ формирования: ввод с клавиатуры(1), генерация случайных чисел(2) или чтение с файла(3):");
    scanf("%d", &S);
    if (S == 1){
        printf("Введите %d целых чисел:\n", N);
        for (int i = 0; i < N; i++) {
            scanf("%d", &M[i]); 
        }
    } else if(S == 2){
        for (int i = 0; i < N; i++) {
            M[i] = (rand() % 100) + 1;
        }
    }else if(S == 3){
        file = fopen("test.txt", "r");
        if (file == NULL) {
            printf("Не удалось открыть файл!\n");
            return; 
        }
        for (int i = 0; i < N; i++) {
            fscanf(file, "%d", &M[i]);
        }
        fclose(file);
    }

    if (num == 1){
        bubble (M,N);
        printf("Отсортированный массив:\n");
        for (int i = 0; i < N; i++) {
            printf("%d ", M[i]);
        }
    }else if (num == 2){
        choice(M,N);
        printf("Отсортированный массив:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", M[i]);
        }
    }
    free(M);
    return;
}
