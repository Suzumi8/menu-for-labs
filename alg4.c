#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
    int height;
} Node;

#define true    1
#define false   0

struct Trunk
{
    struct Trunk* prev;
    char* str;
};

// Helper function to print branches of the binary tree
void showTrunks(struct Trunk* p)
{
    if (p == NULL) {
        return;
    }

    showTrunks(p->prev);
    printf("%s", p->str);
}

void printTree(struct Node* root, struct Trunk* prev, int isLeft)
{
    if (root == NULL) {
        return;
    }


    char* prev_str = "     ";

    struct Trunk* trunk = (struct Trunk*)malloc(sizeof(struct Trunk));   
    trunk->prev = prev;
    trunk->str = prev_str;

    printTree(root->right, trunk, true);

    if (!prev) {
        trunk->str = "-----";
    }
    else if (isLeft)
    {
        trunk->str = ".----";
        prev_str = "    |";
    }
    else {
        trunk->str = "`----";
        prev->str = prev_str;
    }

    showTrunks(trunk);
    //cout << " " << root->data << endl;
    printf(" %d\n", root->key);

    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "    |";

    printTree(root->left, trunk, false);
    free(trunk);
}


int height(Node* node) {
    return node ? node->height : 0;
}

Node* rotateLeft(Node* z) {
    Node* y = z->right;
    z->right = y->left;
    y->left = z;
    z->height = 1 + (height(z->left) > height(z->right) ? height(z->left) : height(z->right));
    y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
    return y;
}

Node* rotateRight(Node* z) {
    Node* y = z->left;
    z->left = y->right;
    y->right = z;
    z->height = 1 + (height(z->left) > height(z->right) ? height(z->left) : height(z->right));
    y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
    return y;
}

Node* insert(Node* node, int key) {
    if (!node) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->key = key;
        newNode->left = newNode->right = NULL;
        newNode->height = 1;
        return newNode;
    }

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node; 

    node->height = 1 + (height(node->left) > height(node->right) ? height(node->left) : height(node->right));

    // Балансировка дерева
    int balance = height(node->left) - height(node->right);

    if (balance > 1 && key < node->left->key)
        return rotateRight(node);
    if (balance < -1 && key > node->right->key)
        return rotateLeft(node);
    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

// Удаление всех листьев на заданном уровне
Node* removeLeaves(Node* node, int level) {
    if (node == NULL) return NULL;

    if (level == 1) {
        if (node->left == NULL && node->right == NULL) {
            free(node);
            return NULL; 
        }
    } else {
        node->left = removeLeaves(node->left, level - 1);
        node->right = removeLeaves(node->right, level - 1);
    }

    return node; 
}

void freeTree(Node* node) {
    if (node) {
        freeTree(node->left);
        freeTree(node->right);
        free(node);
    }
}

void run_alg4() {
    Node* root = NULL;
    FILE* file = fopen("test.txt", "r");
    int key;
    while (fscanf(file, "%d", &key) == 1) {
        root = insert(root, key);
    }
    fclose(file);

    printTree(root, NULL, false);

    removeLeaves(root, 4);

    printTree(root, NULL, false);

    freeTree(root);
    return;
}
