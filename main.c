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

    // Validacao
    if (validarLabirinto(labirinto) == 0)
    {
        printf("Erro! o programa não possui nenhuma entrada ou saida");
        return 1;
    }
    else if (validarLabirinto(labirinto == 1))
    {
        printf("Validação feita com sucesso, sem erros!");
    }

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