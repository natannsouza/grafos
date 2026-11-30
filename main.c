#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define LINHAS 25
#define COLUNAS 71

/*
 * Trabalho de Estrutura de Dados - Labirinto com lama
 * Autor: Natan de Souza
 *
 * Decisoes e justificativas:
 * - Validacao do labirinto:
 * - Representacao do grafo:
 * - Ordem dos vizinhos:
 * - Desempate do Dijkstra:
 * - Formato da saida:
 */

int main(void)
{
    // variaveis
    char labirinto[LINHAS][COLUNAS];
    // entrada
    for (int i = 0; i <= LINHAS; i++)
    {
        for (int j = 0; j <= COLUNAS; j++)
        {

            scanf(" ", &labirinto[LINHAS][COLUNAS]);
        }
    }
    for (int i = 0; i <= LINHAS; i++)
    {
        for (int j = 0; j <= COLUNAS; j++)
        {
            printf("[%s]", labirinto[LINHAS][COLUNAS]);
        }
    }

    // processamento

    // saida

    return 0;
}