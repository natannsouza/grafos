#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define LINHAS 25
#define COLUNAS 71
#define TOTAL (LINHAS * COLUNAS)

/*
 * Labirinto com lama - rascunho de estudo
 * Decisoes e justificativas:
 * - Grade fixa de 25 x 71, com uma posicao extra por linha para '\0'.
 * - Validacao: terminador na coluna 71, comprimento, simbolos e E/S unicos.
 * - Grafo implicito: cada casa livre e um vertice; vizinhos ortogonais
 *   sao calculados sob demanda. Espaco O(TOTAL), sem matriz de pesos.
 * - Vertice numerado por linha * COLUNAS + coluna.
 * - Ordem: cima, direita, baixo, esquerda.
 * - BFS: fila FIFO e marcacao na descoberta garantem menor numero de passos.
 * - Dijkstra: custos positivos de entrada na casa destino (lama 3, demais 1).
 *   Arcos opostos podem ter pesos diferentes. Empate na escolha do menor:
 *   menor numero de vertice; relaxamento apenas se custo estritamente menor.
 *   Varredura linear para selecionar o menor: O(TOTAL^2), suficiente aqui.
 * - Saida: coordenadas a partir de zero, passos, custo e comparacao das
 *   sequencias completas. Sem caminho, nao reconstruir nem comparar.
 */

const int dl[4] = {-1, 0, 1, 0};
const int dc[4] = {0, 1, 0, -1};

int validarLabirinto(char labirinto[LINHAS][COLUNAS + 1])
{
    int contE = 0, contS = 0;
    for (int i = 0; i < LINHAS; i++)
    {
        if (labirinto[i][COLUNAS] != '\0' || strlen(labirinto[i]) != COLUNAS)
        {
            printf("Erro: comprimento invalido na linha %d.\n", i);
            return 0;
        }
        for (int j = 0; j < COLUNAS; j++)
        {
            char c = labirinto[i][j];
            if (c != '#' && c != '~' && c != 'E' && c != 'S' && c != ' ')
            {
                printf("Erro: caractere invalido em (%d, %d).\n", i, j);
                return 0;
            }
            if (c == 'E')
                contE++;
            else if (c == 'S')
                contS++;
        }
    }
    if (contE != 1 || contS != 1)
    {
        printf("Erro: deve haver uma entrada e uma saida. E=%d, S=%d.\n", contE, contS);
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

int idCasa(int lin, int col)
{
    return lin * COLUNAS + col;
}

int localizar(char labirinto[LINHAS][COLUNAS + 1], char alvo)
{
    for (int i = 0; i < LINHAS; i++)
        for (int j = 0; j < COLUNAS; j++)
            if (labirinto[i][j] == alvo)
                return idCasa(i, j);
    return -1;
}

int custoCasa(char labirinto[LINHAS][COLUNAS + 1], int casa)
{
    return labirinto[casa / COLUNAS][casa % COLUNAS] == '~' ? 3 : 1;
}

int bfs(char labirinto[LINHAS][COLUNAS + 1], int entrada, int saida, int pai[TOTAL])
{
    int fila[TOTAL], visitado[TOTAL] = {0};
    int inicio = 0, fim = 0;
    for (int i = 0; i < TOTAL; i++)
        pai[i] = -1;
    fila[fim++] = entrada;
    visitado[entrada] = 1;
    while (inicio < fim)
    {
        int atual = fila[inicio++];
        if (atual == saida)
            return 1;
        for (int d = 0; d < 4; d++)
        {
            int lin = atual / COLUNAS + dl[d];
            int col = atual % COLUNAS + dc[d];
            if (!posicaoValida(labirinto, lin, col))
                continue;
            int vizinho = idCasa(lin, col);
            if (!visitado[vizinho])
            {
                visitado[vizinho] = 1;
                pai[vizinho] = atual;
                fila[fim++] = vizinho;
            }
        }
    }
    return 0;
}

int dijkstra(char labirinto[LINHAS][COLUNAS + 1], int entrada, int saida, int pai[TOTAL])
{
    int dist[TOTAL], definitivo[TOTAL] = {0};
    for (int i = 0; i < TOTAL; i++)
    {
        dist[i] = INT_MAX;
        pai[i] = -1;
    }
    dist[entrada] = 0;
    for (int k = 0; k < TOTAL; k++)
    {
        int atual = -1, menor = INT_MAX;
        for (int i = 0; i < TOTAL; i++)
        {
            if (!definitivo[i] && dist[i] < menor)
            {
                menor = dist[i];
                atual = i;
            }
        }
        if (atual == -1)
            break;
        definitivo[atual] = 1;
        if (atual == saida)
            return 1;
        for (int d = 0; d < 4; d++)
        {
            int lin = atual / COLUNAS + dl[d];
            int col = atual % COLUNAS + dc[d];
            if (!posicaoValida(labirinto, lin, col))
                continue;
            int vizinho = idCasa(lin, col);
            int novo = dist[atual] + custoCasa(labirinto, vizinho);
            if (!definitivo[vizinho] && novo < dist[vizinho])
            {
                dist[vizinho] = novo;
                pai[vizinho] = atual;
            }
        }
    }
    return 0;
}

int reconstruir(int pai[TOTAL], int entrada, int saida, int caminho[TOTAL])
{
    int n = 0, atual = saida;
    while (atual != -1 && n < TOTAL)
    {
        caminho[n++] = atual;
        if (atual == entrada)
            break;
        atual = pai[atual];
    }
    if (atual != entrada)
        return 0;
    for (int i = 0; i < n / 2; i++)
    {
        int temp = caminho[i];
        caminho[i] = caminho[n - 1 - i];
        caminho[n - 1 - i] = temp;
    }
    return n;
}

int custoCaminho(char labirinto[LINHAS][COLUNAS + 1], int caminho[TOTAL], int n)
{
    int custo = 0;
    for (int i = 1; i < n; i++)
        custo += custoCasa(labirinto, caminho[i]);
    return custo;
}

void exibirCaminho(int caminho[TOTAL], int n, int custo)
{
    if (n == 0)
    {
        printf("Saida nao alcancavel.\n");
        return;
    }
    for (int i = 0; i < n; i++)
    {
        printf("(%d, %d)", caminho[i] / COLUNAS, caminho[i] % COLUNAS);
        if (i < n - 1)
            printf(" -> ");
        if ((i + 1) % 8 == 0)
            printf("\n");
    }
    printf("\nPassos: %d\nCusto: %d\n", n - 1, custo);
}

int caminhosIguais(int a[TOTAL], int na, int b[TOTAL], int nb)
{
    if (na != nb)
        return 0;
    for (int i = 0; i < na; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

int main(void)
{
    // variaveis
    int paiBFS[TOTAL], paiDijkstra[TOTAL];
    int caminhoBFS[TOTAL], caminhoDijkstra[TOTAL];
    int entrada, saida, nBFS = 0, nDijkstra = 0;
    int custoBFS = 0, custoDijkstra = 0;

    // entrada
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

    // processamento
    if (!validarLabirinto(labirinto))
        return EXIT_FAILURE;
    entrada = localizar(labirinto, 'E');
    saida = localizar(labirinto, 'S');
    if (bfs(labirinto, entrada, saida, paiBFS))
        nBFS = reconstruir(paiBFS, entrada, saida, caminhoBFS);
    if (dijkstra(labirinto, entrada, saida, paiDijkstra))
        nDijkstra = reconstruir(paiDijkstra, entrada, saida, caminhoDijkstra);
    if (nBFS)
        custoBFS = custoCaminho(labirinto, caminhoBFS, nBFS);
    if (nDijkstra)
        custoDijkstra = custoCaminho(labirinto, caminhoDijkstra, nDijkstra);

    // saida
    printf("Validacao realizada com sucesso!\n");
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
            printf("%c", labirinto[i][j]);
        printf("\n");
    }
    printf("\nBFS - Menos passos\n");
    exibirCaminho(caminhoBFS, nBFS, custoBFS);
    printf("\nDijkstra - Menor custo\n");
    exibirCaminho(caminhoDijkstra, nDijkstra, custoDijkstra);
    if (nBFS && nDijkstra)
    {
        printf("\nComparacao\nBFS: %d passos, custo %d\nDijkstra: %d passos, custo %d\n",
               nBFS - 1, custoBFS, nDijkstra - 1, custoDijkstra);
        if (caminhosIguais(caminhoBFS, nBFS, caminhoDijkstra, nDijkstra))
            printf("Os caminhos sao iguais.\n");
        else if (custoBFS == custoDijkstra)
            printf("Os caminhos sao diferentes, mas possuem o mesmo custo.\n");
        else
            printf("Os caminhos sao diferentes; o de menos passos custa mais.\n");
    }
    else
        printf("\nComparacao nao realizada: saida nao alcancavel.\n");
    return 0;
}