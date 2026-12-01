#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define LINHAS 25
#define COLUNAS 71
#define TOTAL (LINHAS * COLUNAS)

/*
 * Trabalho de Estrutura de Dados - Labirinto com lama
 * Autor: Natan de Souza
 * Decisoes e justificativas:
 * - Grade fixa de 25 x 71, com uma posicao extra por linha para '\0'.
 * - Validacao: terminador na coluna 71, comprimento, simbolos e E/S unicos.
 * - Grafo implicito: cada casa livre e um vertice; vizinhos ortogonais
 *   sao calculados sob demanda. Espaco O(TOTAL), sem matriz de pesos.
 * - Vertices representados por Posicao (linha e coluna).
 * - Ordem: cima, direita, baixo, esquerda.
 * - BFS: fila FIFO e marcacao na descoberta garantem menor numero de passos.
 * - Dijkstra: custos positivos de entrada na casa destino (lama 3, demais 1).
 *   Arcos opostos podem ter pesos diferentes. Empate na escolha do menor:
 *   menor linha e depois menor coluna; relaxamento apenas se custo estritamente menor.
 *   Varredura linear para selecionar o menor: O(TOTAL^2), suficiente aqui.
 * - Saida: coordenadas a partir de zero, passos, custo e comparacao das
 *   sequencias completas. Sem caminho, nao reconstruir nem comparar.
 */

typedef struct
{
    int lin;
    int col;
} Posicao;

const int dl[4] = {-1, 0, 1, 0};
const int dc[4] = {0, 1, 0, -1};

int validarLabirinto(char labirinto[LINHAS][COLUNAS + 1])
{
    int contE = 0, contS = 0;
    for (int i = 0; i < LINHAS; i++)
    {
        if (labirinto[i][COLUNAS] != '\0' || strlen(labirinto[i]) != COLUNAS)
        {
            printf("Erro: comprimento invalido na linha %i.\n", i);
            return 0;
        }
        for (int j = 0; j < COLUNAS; j++)
        {
            char c = labirinto[i][j];
            if (c != '#' && c != '~' && c != 'E' && c != 'S' && c != ' ')
            {
                printf("Erro: caractere invalido em (%i, %i).\n", i, j);
                return 0;
            }
            if (c == 'E') contE++;
            else if (c == 'S') contS++;
        }
    }
    if (contE != 1 || contS != 1)
    {
        printf("Erro: deve haver uma entrada e uma saida. E=%i, S=%i.\n", contE, contS);
        return 0;
    }
    return 1;
}

int posicaoValida(char labirinto[LINHAS][COLUNAS + 1], int lin, int col)
{
    if (lin < 0 || lin >= LINHAS || col < 0 || col >= COLUNAS)
        return 0;
    if (labirinto[lin][col] == '#')
        return 0;
    return 1;
}

int mesmaPosicao(Posicao a, Posicao b)
{
    return a.lin == b.lin && a.col == b.col;
}

int custoCasa(char casa)
{
    return casa == '~' ? 3 : 1;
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

int reconstruir(Posicao pai[LINHAS][COLUNAS], Posicao entrada,
                Posicao saida, Posicao caminho[TOTAL])
{
    int n = 0;
    Posicao atual = saida;

    while (!mesmaPosicao(atual, entrada))
    {
        caminho[n++] = atual;
        atual = pai[atual.lin][atual.col];
    }
    caminho[n++] = entrada;

    for (int i = 0; i < n / 2; i++)
    {
        Posicao temp = caminho[i];
        caminho[i] = caminho[n - 1 - i];
        caminho[n - 1 - i] = temp;
    }
    return n;
}

int custoCaminho(char labirinto[LINHAS][COLUNAS + 1], Posicao caminho[TOTAL], int n)
{
    int custo = 0;
    for (int i = 1; i < n; i++)
        custo += custoCasa(labirinto[caminho[i].lin][caminho[i].col]);
    return custo;
}

void exibirCaminho(Posicao caminho[TOTAL], int n, int custo)
{
    if (n == 0)
    {
        printf("Saida nao alcancavel.\n");
        return;
    }
    for (int i = 0; i < n; i++)
    {
        printf("(%i,%i)", caminho[i].lin, caminho[i].col);
        if (i < n - 1)
            printf(" -> ");
        if ((i + 1) % 8 == 0)
            printf("\n");
    }
    printf("\nPassos: %i\nCusto: %i\n", n - 1, custo);
}

int caminhosIguais(Posicao a[TOTAL], int na, Posicao b[TOTAL], int nb)
{
    if (na != nb)
        return 0;
    for (int i = 0; i < na; i++)
        if (!mesmaPosicao(a[i], b[i]))
            return 0;
    return 1;
}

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
    "#######################################################################"
    };

    // Variaveis
    Posicao entrada = {-1, -1}, saida = {-1, -1};
    Posicao paiBFS[LINHAS][COLUNAS], paiDijkstra[LINHAS][COLUNAS];
    Posicao caminhoBFS[TOTAL], caminhoDijkstra[TOTAL];
    int nBFS = 0, nDijkstra = 0;
    int custoBFS = 0, custoDijkstra = 0;

    // Validacao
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

    // Processamento: BFS e Dijkstra
    if (bfs(labirinto, entrada, saida, paiBFS))
    {
        nBFS = reconstruir(paiBFS, entrada, saida, caminhoBFS);
        custoBFS = custoCaminho(labirinto, caminhoBFS, nBFS);
    }
    if (dijkstra(labirinto, entrada, saida, paiDijkstra, &custoDijkstra))
        nDijkstra = reconstruir(paiDijkstra, entrada, saida, caminhoDijkstra);

    // Exibicao do labirinto
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
            printf("%c", labirinto[i][j]);
        printf("\n");
    }

    // Exibicao dos caminhos
    printf("\nBFS - Menos passos\n");
    exibirCaminho(caminhoBFS, nBFS, custoBFS);
    printf("\nDijkstra - Menor custo\n");
    exibirCaminho(caminhoDijkstra, nDijkstra, custoDijkstra);

    // Comparacao
    if (nBFS == 0 || nDijkstra == 0)
        printf("\nComparacao nao realizada: saida nao alcancavel.\n");
    else
    {
        printf("\nComparacao\n");
        printf("BFS: %i passos, custo %i\n", nBFS - 1, custoBFS);
        printf("Dijkstra: %i passos, custo %i\n", nDijkstra - 1, custoDijkstra);
        if (caminhosIguais(caminhoBFS, nBFS, caminhoDijkstra, nDijkstra))
            printf("Mesmo caminho.\n");
        else if (custoBFS == custoDijkstra)
            printf("Caminhos diferentes com o mesmo custo.\n");
        else
            printf("Caminhos diferentes: o de menos passos custa mais.\n");
    }
    return 0;
}
