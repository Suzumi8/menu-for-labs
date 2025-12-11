#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

void append(struct Node** head_ref, int new_data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node)); 
    if (newNode == NULL) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        return; 
    }
    newNode->data = new_data;
    newNode->next = NULL;

    struct Node* last = *head_ref;
    
    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;
    }

    while (last->next != NULL)
        last = last->next;

    last->next = newNode; 
}

struct Node* Uniques(struct Node* head, int maxValue) {
    int* freq = (int*)calloc(maxValue + 1, sizeof(int)); 
    struct Node* current = head;

    while (current != NULL) {
        if (current->data >= 0 && current->data <= maxValue) {
            freq[current->data]++;
        }
        current = current->next;
    }

    struct Node* prev = NULL;
    current = head;

    while (current != NULL) {
        if (freq[current->data] == 1) {
            if (prev == NULL) {
                struct Node* temp = current;
                head = current->next;
                current = head;
                free(temp);
            } else {
                prev->next = current->next;
                free(current);
                current = prev->next;
            }
        } else {
            prev = current;
            current = current->next;
        }
    }

    free(freq);
    return head; 
}

void deleteList(struct Node** head_ref) {
    struct Node* current = *head_ref;
    struct Node* nextNode;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    *head_ref = NULL;
}

void printList(struct Node* node) {
    while (node != NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

void run_alg3() {
    struct Node* head = NULL;
    int n, value;
    
    printf("Введите количество элементов списка: ");
    scanf("%d", &n);

    printf("Введите элементы списка:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        append(&head, value);
    }

    printf("Исходный список: ");
    printList(head);

    head = Uniques(head, 100);

    printf("Список после удаления уникальных элементов: ");
    printList(head);

    deleteList(&head);

    return;
}

