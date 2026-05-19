#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

int menu_avl();
int menu_rubro();

int main() {
    int escolha;

    while (1) {
        printf("\n===============================================");
        printf("\n     GOOGLE SEARCH ENGINE - BETA MODULE        ");
        printf("\n===============================================");
        printf("\n1. Executar Modulo: Arvore AVL");
        printf("\n2. Executar Modulo: Arvore Rubro-Negra");
        printf("\n3. Encerrar Sistema");
        printf("\n===============================================");
        printf("\nEscolha a estrutura de dados desejada: ");

        if (scanf("%d", &escolha) != 1) {
            printf("Entrada invalida!\n");
            break;
        }

        switch (escolha) {
            case 1:
                printf("\n[Google] Inicializando modulo Arvore AVL...\n");
                menu_avl(); // Chama o código do seu arquivo avl_tree.c
                break;
            case 2:
                printf("\n[Google] Inicializando modulo Arvore Rubro-Negra...\n");
                menu_rubro(); // Chama o código do seu arquivo rb_tree.c
                break;
            case 3:
                printf("\n[Google] Desconectando dos modulos internos. Encerrando...\n");
                exit(0);
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    }
    return 0;
}