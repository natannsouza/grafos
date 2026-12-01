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

// Estruturas

typedef struct
{
    int lin;
    int col;
} Posicao;

// Funcoes auxiliares

int validarLabirinto(char labirinto[LINHAS][COLUNAS + 1])
{
    int contE = 0, contS = 0;

    for (int i = 0; i < LINHAS; i++)
    {
        if (strlen(labirinto[i]) != COLUNAS)
        {
            printf("Erro na linha %d: possui %zu caracteres. Esperado: %d\n",
                   i, strlen(labirinto[i]), COLUNAS);

            return 0;
        }

        for (int j = 0; j < COLUNAS; j++)
        {
            if (labirinto[i][j] != '#' &&
                labirinto[i][j] != '~' &&
                labirinto[i][j] != 'E' &&
                labirinto[i][j] != 'S' &&
                labirinto[i][j] != ' ')
            {
                return 0;
            }

            if (labirinto[i][j] == 'E')
            {
                contE++;
            }
            else if (labirinto[i][j] == 'S')
            {
                contS++;
            }
        }
    }

    if (contE != 1 || contS != 1)
    {
        return 0;
    }

    return 1;
}

int bfs(char labirinto[LINHAS][COLUNAS + 1], Posicao entrada,
        Posicao saida, Posicao pai[LINHAS][COLUNAS])
{
    int visitado[LINHAS][COLUNAS] = {0};
    Posicao fila[TOTAL];
    int inicio = 0, fim = 0;

    fila[fim++] = entrada;
    visitado[entrada.lin][entrada.col] = 1;

    while (inicio < fim)
    {
        Posicao atual = fila[inicio++];
        if (mesmaPosicao(atual, saida))
            return 1;

        for (int k = 0; k < 4; k++)
        {
            int lin = atual.lin + dl[k];
            int col = atual.col + dc[k];

            if (posicaoValida(labirinto, lin, col) && !visitado[lin][col])
            {
                visitado[lin][col] = 1;
                pai[lin][col] = atual;
                Posicao vizinho = {lin, col};
                fila[fim++] = vizinho;
            }
        }
    }
    return 0;
}

int mesmaPosicao(Posicao a, Posicao b)
{
    return a.lin == b.lin && a.col == b.col;
}

int custoCasa(char casa)
{
    return casa == '~' ? 3 : 1;
}

int dijkstra(char labirinto[LINHAS][COLUNAS + 1], Posicao entrada,
             Posicao saida, Posicao pai[LINHAS][COLUNAS], int *custo)
{
    int distancia[LINHAS][COLUNAS];
    int definitivo[LINHAS][COLUNAS] = {0};

    for (int i = 0; i < LINHAS; i++)
        for (int j = 0; j < COLUNAS; j++)
            distancia[i][j] = INT_MAX;

    distancia[entrada.lin][entrada.col] = 0;

    while (1)
    {
        Posicao atual = {-1, -1};
        int menor = INT_MAX;

        // Seleciona a menor distancia ainda nao definitiva.
        for (int i = 0; i < LINHAS; i++)
        {
            for (int j = 0; j < COLUNAS; j++)
            {
                if (!definitivo[i][j] && distancia[i][j] < menor)
                {
                    menor = distancia[i][j];
                    atual.lin = i;
                    atual.col = j;
                }
            }
        }

        if (atual.lin == -1)
            return 0;

        definitivo[atual.lin][atual.col] = 1;
        if (mesmaPosicao(atual, saida))
        {
            *custo = menor;
            return 1;
        }

        // Relaxamento dos vizinhos.
        for (int k = 0; k < 4; k++)
        {
            int lin = atual.lin + dl[k];
            int col = atual.col + dc[k];

            if (posicaoValida(labirinto, lin, col) && !definitivo[lin][col])
            {
                int novoCusto = menor + custoCasa(labirinto[lin][col]);
                if (novoCusto < distancia[lin][col])
                {
                    distancia[lin][col] = novoCusto;
                    pai[lin][col] = atual;
                }
            }
        }
    }
}
int posicaoValida(char labirinto[LINHAS][COLUNAS + 1], int lin, int col)
{
    if (lin < 0 || lin >= LINHAS || col < 0 || col >= COLUNAS)
    {
        return 0;
    }

    if (labirinto[lin][col] == '#')
    {
        return 0;
    }

    return 1;
}

// Funcao principal

int main(void)
{
    // Representacao do labirinto
    char labirinto[LINHAS][COLUNAS + 1] = {
        "#######################################################################",
        "#E  #                 #         #       #             ~       #       #",
        "###~# ### # ### ### # # ####### ##### ### ######### ##~## ### ####### #",
        "#       # #   # #   #   #        ~~ # ~ ~ #   #  ~  #  ~#   #~  #   # #",
        "# ### ###~### # # ##### # #### ####~##### ### # ##### # ### ### # # # #",
        "#   #~#   #   # #     # #   #~    #~~ # ~   ~   #     # ~ #   # ~ #   #",
        "### #~# ### ### ##### # ### # ### ### ### # ##### ####### # #~####### #",
        "# #   # #  ~  #   #   #     #   # #     # #         #       #     #   #",
        "# # # # ##### ##### ########### # #####~##### ####### ##### # #~# # ###",
        "# # # # #   #    ~#  ~          #     #     # # #     #       #~# ~   #",
        "# # # # # # ### # #####~#### ######## ##### # # # ##### ####### ##### #",
        "#   #  ~# # ~ # # #     #           # #   # #  ~#   # #  ~# #   #  ~ ~#",
        "# ### # # ### # #~# # # ##### ####### # ### # # ### # ### # # #~# #####",
        "#   # #   #~# #~#   # # #     #   ~ # # ~   # #  ~# # ~ # # # # #     #",
        "### # ##### # # ##### # # #####~### # #~##### # # # # ### # # ##### #~#",
        "# # ~       # #~    # #~  #   ~ # #       #     # # # #   # # #   # # #",
        "# # # ####### # ###~# ##### ## ## ####### ####### # #~# ###   # # #~#~#",
        "#   #  ~~ # ~ #   # # #   # #     #     #   #   # # #       #   # # # #",
        "#~### # # # ### # ### #~# # ### # # #~# ### ### # # #### ##~#####   # #",
        "#   # # #   # # #   #   #   #~ ~# # # #   # ~ # # #   #~  # #     # # #",
        "### # # ##### # ### ######### ### # # ####### #~#~### # # # #~##### # #",
        "# #~~ # #    ~  #~  ~     #  ~#     #     #       ~ #~  # # #   #   # #",
        "# # ###   ####### ###~##### # # ###### ## # ############# # ### # #####",
        "#      ~#           #    ~  #   ~    ~   ~   ~~           #   #  ~   S#",
        "#######################################################################"};
    // Declaracao das variaveis
    Posicao entrada;
    Posicao saida;

    // Deslocamentos: cima, direita, baixo e esquerda
    // int dl[4] = {-1, 0, 1, 0};
    // int dc[4] = {0, 1, 0, -1};

    // Validacao do labirinto
    if (validarLabirinto(labirinto) == 0)
    {
        printf("Erro! Labirinto invalido!\n");
        return 1;
    }

    printf("Validacao realizada com sucesso!\n");

    // Localizacao da entrada e saida
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            if (labirinto[i][j] == 'E')
            {
                entrada.lin = i;
                entrada.col = j;
            }
            else if (labirinto[i][j] == 'S')
            {
                saida.lin = i;
                saida.col = j;
            }
        }
    }
    printf("Entrada: [%i][%i]\n", entrada.lin, entrada.col);
    printf("Saida: [%i][%i]\n", saida.lin, saida.col);

    // Busca em largura (BFS)

    // Algoritmo de Dijkstra

    // Reconstrucao dos caminhos

    // Exibicao dos resultados
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            printf("%c", labirinto[i][j]);
        }

        printf("\n");
    }

    return 0;
}