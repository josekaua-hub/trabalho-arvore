#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h> 

// Definição das cores dos nós
typedef enum { RED, BLACK } Color;

typedef struct Node {
    int key;
    Color color;
    struct Node *left, *right, *parent;
} Node;

// Nó sentinela universal (NIL) que representa as folhas pretas na Rubro-Negra
Node NIL_NODE = { 0, BLACK, NULL, NULL, NULL };
Node* NIL = &NIL_NODE;

Node* createNode(int key) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) { printf("Erro de memoria!\n"); exit(1); }
    n->key = key;
    n->color = RED; // Todo nó novo nasce vermelho
    n->left = NIL;
    n->right = NIL;
    n->parent = NIL;
    return n;
}

// Rotação à Esquerda
void rotateLeft(Node** root, Node* x) {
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

// Rotação à Direita
void rotateRight(Node** root, Node* y) {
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

// Ajuste de propriedades após inserção (Infix_Fixup)
void insertFixup(Node** root, Node* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            Node* y = z->parent->parent->right; // Tio
            if (y->color == RED) { // Caso 1: Tio é vermelho
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) { // Caso 2: Z é filho da direita
                    z = z->parent;
                    rotateLeft(root, z);
                }
                // Caso 3: Z é filho da esquerda
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(root, z->parent->parent);
            }
        } else { // Caso espelhado (Pai é filho da direita)
            Node* y = z->parent->parent->left; // Tio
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
    (*root)->color = BLACK; // A raiz deve ser sempre preta
}

void insert(Node** root, int key) {
    Node* z = createNode(key);
    Node* y = NIL;
    Node* x = *root;

    while (x != NIL) {
        y = x;
        if (z->key < x->key) x = x->left;
        else if (z->key > x->key) x = x->right;
        else { free(z); return; } // Chaves duplicadas ignoradas
    }

    z->parent = y;
    if (y == NIL) *root = z;
    else if (z->key < y->key) y->left = z;
    else y->right = z;

    insertFixup(root, z);
}

// Substituição de subárvores para a remoção
void rbTransplant(Node** root, Node* u, Node* v) {
    if (u->parent == NIL) *root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    v->parent = u->parent;
}

Node* minValueNode(Node* node) {
    while (node->left != NIL) node = node->left;
    return node;
}

// Ajuste de propriedades após remoção (Delete_Fixup)
void deleteFixup(Node** root, Node* x) {
    while (x != *root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node* w = x->parent->right; // Irmão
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
        } else { // Caso espelhado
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

void deleteNode(Node** root, int key) {
    Node* z = *root;
    while (z != NIL && z->key != key) {
        if (key < z->key) z = z->left;
        else z = z->right;
    }
    if (z == NIL) return; // Nó não encontrado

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

volatile Node* search(Node* root, int key) {
    if (root == NIL || root->key == key) return root;
    return (key < root->key) ? search(root->left, key) : search(root->right, key);
}

int main() {
    Node* root = NIL;
    int choice, value;
    srand((unsigned int)time(NULL));

    LARGE_INTEGER freq, inicio, fim;
    QueryPerformanceFrequency(&freq); 

    while (1) {
        printf("\n=================================");
        printf("\n1. Inserir Manual");
        printf("\n2. Remover");
        printf("\n3. Buscar (Media de 1 Milhao de buscas)");
        printf("\n4. TESTE 10K ALEATORIOS");
        printf("\n5. Sair");
        printf("\n=================================\nEscolha: ");
        
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1 || choice == choice == 2 || choice == 3) {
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
            break;
        }
    }
    return 0;
}