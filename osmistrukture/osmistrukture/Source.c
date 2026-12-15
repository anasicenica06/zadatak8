#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int value;
    struct node* left;
    struct node* right;
} Node;

Node* insert(Node* root, int x) {
    if (root == NULL) {
        root = (Node*)malloc(sizeof(Node));

        if (root == NULL)
            exit(EXIT_FAILURE);

        root->value = x;
        root->left = NULL;
        root->right = NULL;

        return root;
    }

    if (x < root->value)
        root->left = insert(root->left, x);
    else
        root->right = insert(root->right, x);

    return root;
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->value);
        inorder(root->right);
    }
}

void preorder(Node* root) {
    if (root != NULL) {
        printf("%d ", root->value);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->value);
    }
}

int height(Node* root) {
    if (root == NULL)
        return 0;

    int l = height(root->left);
    int r = height(root->right);

    return 1 + (l > r ? l : r);
}

void printlevel(Node* root, int level) {
    if (root == NULL)
        return;

    if (level == 1)
        printf("%d ", root->value);
    else {
        printlevel(root->left, level - 1);
        printlevel(root->right, level - 1);
    }
}

void levelorder(Node* root) {
    int h = height(root);

    for (int i = 1; i <= h; i++)
        printlevel(root, i);
}

Node* minimum(Node* root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deltree(Node* root, int x) {
    if (root == NULL)
        return NULL;

    if (x < root->value)
        root->left = deltree(root->left, x);

    else if (x > root->value)
        root->right = deltree(root->right, x);

    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }

        Node* temp = minimum(root->right);
        root->value = temp->value;
        root->right = deltree(root->right, temp->value);
    }

    return root;
}

Node* find(Node* root, int x) {
    if (root == NULL || root->value == x)
        return root;

    if (x < root->value)
        return find(root->left, x);

    return find(root->right, x);
}

void freem(Node* root) {
    if (root != NULL) {
        freem(root->left);
        freem(root->right);
        free(root);
    }
}

int main(void) {
    Node* root = NULL;
    int choice, x;

    do {
        printf("\n1. Unos elementa\n");
        printf("2. Inorder\n");
        printf("3. Preorder\n");
        printf("4. Postorder\n");
        printf("5. Level order\n");
        printf("6. Brisanje elementa\n");
        printf("7. Trazenje elementa\n");
        printf("8. Izlaz\n");
        printf("Izaberi: ");

        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 1 || choice == 6 || choice == 7) {
            printf("Unesi element: ");

            if (scanf("%d", &x) != 1)
                break;
        }

        switch (choice) {
        case 1:
            root = insert(root, x);
            break;

        case 2:
            inorder(root);
            break;

        case 3:
            preorder(root);
            break;

        case 4:
            postorder(root);
            break;

        case 5:
            levelorder(root);
            break;

        case 6:
            root = deltree(root, x);
            break;

        case 7:
            if (find(root, x) != NULL)
                printf("Element postoji!\n");
            else
                printf("Element ne postoji!\n");
            break;

        case 8:
            printf("Izlaz iz programa.\n");
            break;

        default:
            printf("Pogresan izbor!\n");
        }

        printf("\n");

    } while (choice != 8);

    freem(root);

    return 0;
}