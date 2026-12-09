
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int *keys;
    struct Node **children;
    int n;
    int leaf;
} Node;

typedef struct {
    int order;
    Node *root;
} BTree;

typedef struct {
    int key;
    Node *right;
} Split;

Node *createNode(int order, int leaf) {
    Node *node = malloc(sizeof(Node));

    node->keys = malloc(order * sizeof(int));
    node->children = malloc((order + 1) * sizeof(Node *));
    node->n = 0;
    node->leaf = leaf;

    return node;
}

int search(Node *node, int key) {
    if (node == NULL)
        return 0;

    int i = 0;

    while (i < node->n && key > node->keys[i])
        i++;

    if (i < node->n && key == node->keys[i])
        return 1;

    if (node->leaf)
        return 0;

    return search(node->children[i], key);
}

Split insertRecursive(Node *node, int key, int order) {
    int i = 0;
    Split result = {-1, NULL};

    if (node->leaf) {
        while (i < node->n && node->keys[i] < key)
            i++;

        for (int j = node->n; j > i; j--)
            node->keys[j] = node->keys[j - 1];

        node->keys[i] = key;
        node->n++;
    } else {
        while (i < node->n && key > node->keys[i])
            i++;

        result = insertRecursive(node->children[i], key, order);

        if (result.right == NULL)
            return result;

        for (int j = node->n; j > i; j--)
            node->keys[j] = node->keys[j - 1];

        for (int j = node->n + 1; j > i + 1; j--)
            node->children[j] = node->children[j - 1];

        node->keys[i] = result.key;
        node->children[i + 1] = result.right;
        node->n++;
    }

    if (node->n < order)
        return (Split){-1, NULL};

    // Split the overflowing node
    int mid = node->n / 2;
    int median = node->keys[mid];

    Node *right = createNode(order, node->leaf);

    right->n = node->n - mid - 1;

    for (int j = 0; j < right->n; j++)
        right->keys[j] = node->keys[mid + 1 + j];

    if (!node->leaf) {
        for (int j = 0; j <= right->n; j++)
            right->children[j] = node->children[mid + 1 + j];
    }

    node->n = mid;

    return (Split){median, right};
}

void insert(BTree *tree, int key) {
    if (search(tree->root, key)) {
        printf("Duplicate key; tree unchanged.\n");
        return;
    }

    Split result = insertRecursive(
        tree->root, key, tree->order
    );

    if (result.right != NULL) {
        Node *newRoot = createNode(tree->order, 0);

        newRoot->keys[0] = result.key;
        newRoot->children[0] = tree->root;
        newRoot->children[1] = result.right;
        newRoot->n = 1;

        tree->root = newRoot;
    }
}

void printInorder(Node *node) {
    int i;

    for (i = 0; i < node->n; i++) {
        if (!node->leaf)
            printInorder(node->children[i]);

        printf("%d ", node->keys[i]);
    }

    if (!node->leaf)
        printInorder(node->children[i]);
}

void printLevel(Node *node, int current, int target) {
    if (current == target) {
        printf("[");
        for (int i = 0; i < node->n; i++) {
            printf("%d", node->keys[i]);

            if (i < node->n - 1)
                printf(" | ");
        }
        printf("]  ");
        return;
    }

    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++)
            printLevel(node->children[i],
                       current + 1, target);
    }
}

int height(Node *node) {
    if (node->leaf)
        return 0;

    return 1 + height(node->children[0]);
}

void display(Node *root) {
    int h = height(root);

    for (int i = 0; i <= h; i++) {
        printf("Level %d: ", i);
        printLevel(root, 0, i);
        printf("\n");
    }
}

int main() {
    BTree tree;

    int n, order, key;

    printf("Enter number of keys: ");
    scanf("%d", &n);

    int *values = malloc(n * sizeof(int));

    printf("Enter keys: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &values[i]);

    printf("Enter B-Tree order (minimum 3): ");
    scanf("%d", &order);

    if (order < 3) {
        printf("Invalid order.\n");
        free(values);
        return 0;
    }

    tree.order = order;
    tree.root = createNode(order, 1);

    printf("\nInitial tree:\n");
    display(tree.root);

    for (int i = 0; i < n; i++) {
        key = values[i];

        printf("\nStep %d: Insert %d\n", i + 1, key);

        insert(&tree, key);

        display(tree.root);

        printf("In-order: ");
        printInorder(tree.root);
        printf("\n");
    }

    printf("\nFinal tree:\n");
    display(tree.root);

    printf("\nFinal in-order: ");
    printInorder(tree.root);

    printf("\n");

    free(values);
    return 0;
}
