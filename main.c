#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define LINHAS 25
#define COLUNAS 71

typedef struct
{
    int lin;
    int col;
} Posicao;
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

int validarLabirinto(char labirinto[LINHAS][COLUNAS + 1])
{
    int contE = 0, contS = 0;
    for (int i = 0; i < LINHAS; i++)
    {
        if (strlen(labirinto[i]) != COLUNAS)
        {
            return 0;
        }
        for (int j = 0; j < COLUNAS; j++)
        {
            if (labirinto[i][j] != '#' && labirinto[i][j] != '~' && labirinto[i][j] != 'E' && labirinto[i][j] != 'S' && labirinto[i][j] != ' ')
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

int main(void)
{
    Posicao entrada;
    Posicao saida;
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

    // Validacao
    if (validarLabirinto(labirinto) == 0)
    {
        printf("Erro! labirinto invalido!");
        return 1;
    }

    printf("validacao realizada com sucesso!\n");

    int dl[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};

    // Representacao do grafo

    // Processamento

    // Saida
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