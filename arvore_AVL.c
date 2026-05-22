#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

typedef struct Node {
    int key, height;
    struct Node* left, * right;
} Node;

static int getHeight(Node* n) {
    return n ? n->height : 0;
}

static int maximo(int a, int b) {
    return (a > b) ? a : b;
}

static int getFB(Node* n) {
    return n ? getHeight(n->left) - getHeight(n->right) : 0;
}

static Node* createNode(int key) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) {
        printf("Erro de memoria!\n");
        exit(1);
    }
    n->key = key;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

static Node* rotate(Node* p, int dir) {
    Node* c = dir ? p->left : p->right;
    Node* t = dir ? c->right : c->left;

    if (dir) {
        c->right = p;
        p->left = t;
    }
    else {
        c->left = p;
        p->right = t;
    }

    p->height = 1 + maximo(getHeight(p->left), getHeight(p->right));
    c->height = 1 + maximo(getHeight(c->left), getHeight(c->right));

    return c;
}

static Node* balanceNode(Node* root) {
    root->height = 1 + maximo(getHeight(root->left), getHeight(root->right));
    int fb = getFB(root);

    if (fb > 1) {
        if (getFB(root->left) < 0)
            root->left = rotate(root->left, 0);
        return rotate(root, 1);
    }

    if (fb < -1) {
        if (getFB(root->right) > 0)
            root->right = rotate(root->right, 1);
        return rotate(root, 0);
    }

    return root;
}

static Node* insert(Node* node, int key) {
    if (!node)
        return createNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    return balanceNode(node);
} 

static Node* minValueNode(Node* node) {
    while (node && node->left)
        node = node->left;
    return node;
}

static Node* deleteNode(Node* root, int key) {
    if (!root)
        return root;

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            free(root);
            return temp;
        }
        Node* temp = minValueNode(root->right);
        root->key = temp->key;
        root->right = deleteNode(root->right, temp->key);
    }

    return balanceNode(root);
}

static volatile Node* search(Node* root, int key) {
    if (!root || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);

    return search(root->right, key);
}

// FUNÇÃO DE IMPRESSÃO EXIGIDA PELO PROJETO
static void printTreeAVL(Node* root, int space) {
    int COUNT = 5; 
    if (root == NULL) return;

    space += COUNT;

    printTreeAVL(root->right, space);

    printf("\n");
    for (int i = COUNT; i < space; i++) printf(" ");
    printf("%d(h:%d)\n", root->key, root->height);

    printTreeAVL(root->left, space);
}

int menu_avl() {
    Node* root = NULL;
    int choice, value;
    srand((unsigned int)time(NULL));

    LARGE_INTEGER freq, inicio, fim;
    QueryPerformanceFrequency(&freq); 

    while (1) {
        printf("\n=================================");
        printf("\n[MODULO AVL] Selecione a operacao:");
        printf("\n1. Inserir Manual");
        printf("\n2. Remover");
        printf("\n3. Buscar (Media de 1 Milhao de buscas)");
        printf("\n4. TESTE 10K ALEATORIOS");
        printf("\n5. Visualizar Estrutura da Arvore");
        printf("\n6. Voltar ao Menu Principal");
        printf("\n=================================\nEscolha: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Entrada invalida.\n");
            break;
        }

        if (choice == 1 || choice == 2 || choice == 3) {
            printf("Digite o valor: ");
            scanf("%d", &value);
        }

        if (choice == 1) { 
            root = insert(root, value); 
            printf("Inserido com sucesso!\n"); 
        }
        else if (choice == 2) { 
            root = deleteNode(root, value); 
            printf("Operacao de remocao concluida.\n"); 
        }
        else if (choice == 3) {
            volatile Node* f = NULL;
            int iteracoes = 1000000;

            printf("\nExecutando %d buscas...\n", iteracoes);

            QueryPerformanceCounter(&inicio);
            for (int i = 0; i < iteracoes; i++) {
                f = search(root, value);
            }
            QueryPerformanceCounter(&fim);

            double tempo_ns = ((double)(fim.QuadPart - inicio.QuadPart) * 1000000000.0) / (double)freq.QuadPart;
            double medio_ns = tempo_ns / iteracoes;
            double total_ms = tempo_ns / 1000000.0;

            printf("\nElemento %s\n", f ? "ENCONTRADO" : "NAO ENCONTRADO");
            printf("Tempo TOTAL: %.3f ms\n", total_ms);
            printf("Tempo MEDIO por busca: %.3f ns\n", medio_ns);
        }
        else if (choice == 4) {
            printf("\nInserindo 10.000 elementos...\n");

            QueryPerformanceCounter(&inicio);
            for (int i = 0; i < 10000; i++) {
                root = insert(root, rand() % 100000);
            }
            QueryPerformanceCounter(&fim);

            double tempo_ms = ((double)(fim.QuadPart - inicio.QuadPart) * 1000.0) / (double)freq.QuadPart;
            printf("\nTempo total de insercao: %.3f ms\n", tempo_ms);
        }
        else if (choice == 5) {
            printf("\n--- ESTRUTURA ATUAL DA ARVORE AVL (Deitada) ---\n");
            if (!root) printf("Arvore vazia!\n");
            else printTreeAVL(root, 0);
            printf("-----------------------------------------------\n");
        }
        else if (choice == 6) {
            break; 
        }
        else {
            printf("Opcao invalida!\n");
        }
    }
    return 0;
}