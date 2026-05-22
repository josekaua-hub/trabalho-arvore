#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h> 

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int key;
    Color color;
    struct Node *left, *right, *parent;
} Node;

static Node NIL_NODE = { 0, BLACK, NULL, NULL, NULL };
static Node* NIL = &NIL_NODE;

static Node* createNode(int key) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) { printf("Erro de memoria!\n"); exit(1); }
    n->key = key;
    n->color = RED; 
    n->left = NIL;
    n->right = NIL;
    n->parent = NIL;
    return n;
}

static void rotateLeft(Node** root, Node* x) {
    Node* y = x->right;
    x->right = y->left;
    if (y->left != NIL) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL) *root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

static void rotateRight(Node** root, Node* y) {
    Node* x = y->left;
    y->left = x->right;
    if (x->right != NIL) x->right->parent = y;
    x->parent = y->parent;
    if (y->parent == NIL) *root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    x->right = y;
    y->parent = x;
}

static void insertFixup(Node** root, Node* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            Node* y = z->parent->parent->right; 
            if (y->color == RED) { 
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) { 
                    z = z->parent;
                    rotateLeft(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(root, z->parent->parent);
            }
        } else { 
            Node* y = z->parent->parent->left; 
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rotateRight(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateLeft(root, z->parent->parent);
            }
        }
    }
    (*root)->color = BLACK; 
}

static void insert(Node** root, int key) {
    Node* z = createNode(key);
    Node* y = NIL;
    Node* x = *root;

    while (x != NIL) {
        y = x;
        if (z->key < x->key) x = x->left;
        else if (z->key > x->key) x = x->right;
        else { free(z); return; } 
    }

    z->parent = y;
    if (y == NIL) *root = z;
    else if (z->key < y->key) y->left = z;
    else y->right = z;

    insertFixup(root, z);
}

static void rbTransplant(Node** root, Node* u, Node* v) {
    if (u->parent == NIL) *root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    v->parent = u->parent;
}

static Node* minValueNode(Node* node) {
    while (node->left != NIL) node = node->left;
    return node;
}

static void deleteFixup(Node** root, Node* x) {
    while (x != *root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node* w = x->parent->right; 
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rotateLeft(root, x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rotateRight(root, w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                rotateLeft(root, x->parent);
                x = *root;
            }
        } else { 
            Node* w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rotateRight(root, x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    rotateLeft(root, w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rotateRight(root, x->parent);
                x = *root;
            }
        }
    }
    x->color = BLACK;
}

static void deleteNode(Node** root, int key) {
    Node* z = *root;
    while (z != NIL && z->key != key) {
        if (key < z->key) z = z->left;
        else z = z->right;
    }
    if (z == NIL) return; 

    Node* y = z;
    Node* x;
    Color y_original_color = y->color;

    if (z->left == NIL) {
        x = z->right;
        rbTransplant(root, z, z->right);
    } else if (z->right == NIL) {
        x = z->left;
        rbTransplant(root, z, z->left);
    } else {
        y = minValueNode(z->right);
        y_original_color = y->color;
        x = y->right;
        if (y->parent == z) x->parent = y;
        else {
            rbTransplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        rbTransplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    free(z);
    if (y_original_color == BLACK) deleteFixup(root, x);
}

static volatile Node* search(Node* root, int key) {
    if (root == NIL || root->key == key) return root;
    return (key < root->key) ? search(root->left, key) : search(root->right, key);
}

// FUNÇÃO DE IMPRESSÃO VISUAL EXIGIDA PELO PROJETO (COM INDICAÇÃO DE CORES)
static void printTreeRB(Node* root, int space) {
    int COUNT = 5;
    if (root == NIL) return;

    space += COUNT;

    printTreeRB(root->right, space);

    printf("\n");
    for (int i = COUNT; i < space; i++) printf(" ");
    printf("%d(%s)\n", root->key, root->color == RED ? "V" : "P");

    printTreeRB(root->left, space);
}

int menu_rubro() {
    Node* root = NIL;
    int choice, value;
    srand((unsigned int)time(NULL));

    LARGE_INTEGER freq, inicio, fim;
    QueryPerformanceFrequency(&freq); 

    while (1) {
        printf("\n=================================");
        printf("\n[MODULO RUBRO-NEGRA] Selecione a operacao:");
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
            insert(&root, value); 
            printf("Inserido com sucesso!\n"); 
        }
        else if (choice == 2) { 
            deleteNode(&root, value); 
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

            printf("\nElemento %s\n", f != NIL ? "ENCONTRADO" : "NAO ENCONTRADO");
            printf("Tempo TOTAL: %.3f ms\n", total_ms);
            printf("Tempo MEDIO por busca: %.3f ns\n", medio_ns);
        }
        else if (choice == 4) {
            printf("\nInserindo 10.000 elementos...\n");

            QueryPerformanceCounter(&inicio);
            for (int i = 0; i < 10000; i++) {
                insert(&root, rand() % 100000);
            }
            QueryPerformanceCounter(&fim);

            double tempo_ms = ((double)(fim.QuadPart - inicio.QuadPart) * 1000.0) / (double)freq.QuadPart;
            printf("\nTempo total de insercao: %.3f ms\n", tempo_ms);
        }
        else if (choice == 5) {
            printf("\n--- ESTRUTURA ATUAL DA ARVORE RUBRO-NEGRA (Deitada) ---\n");
            if (root == NIL) printf("Arvore vazia!\n");
            else printTreeRB(root, 0);
            printf("------------------------------------------------------\n");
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