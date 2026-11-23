#include <stdio.h>
#include "jogo.h"
#include <raylib.h>

int carregar_mapa(const char *carregaMapa, Jogo *j) {

    FILE *arquivo = fopen(carregaMapa, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo. Encerrando...\n ");
        return 0;
    }
    else
    {
        int l, c;
        j->cristais = 0;
        fscanf(arquivo, "%d %d %d %d", &j->linhas, &j->colunas, &j->energia, &j->MetaCristais);

        for(l = 0; l < j->linhas; l++)
        {
            for(c = 0; c < j->colunas; c++)
            {
                fscanf(arquivo, " %c", &j->mapa[l][c]);

                if (j->mapa[l][c] == 'P')
                {
                    j->JogadorLinha = l;
                    j->JogadorColuna = c;
                    j->mapa[l][c] = '.';
                }

                if (j->mapa[l][c] == 'C')
                {
                    j->cristais++;
                }
            }
        }

        fclose(arquivo);
    }

    return 1;
}

void desenhar_mapa(Jogo *j) {
printf("Desenhando mapa: %d linhas x %d colunas\n", j->linhas, j->colunas);
    int l, c;

    for (l = 0; l < j->linhas; l++) {
        for (c = 0; c < j->colunas; c++) {
            int x = c * 32;
            int y = l * 32;

            if (j->mapa[l][c] == '#') {
                DrawRectangle(x, y, 32, 32, DARKGRAY);
            }
            else
            {
                DrawRectangle(x, y, 32, 32, LIGHTGRAY);
            }
        }
    }
}
