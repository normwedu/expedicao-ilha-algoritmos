#include <stdio.h>
#include "jogo.h"
#include <raylib.h>
#include <string.h>

int carregar_mapa(const char *carregaMapa, Jogo *j)
{

    FILE *arquivo = fopen(carregaMapa, "r");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo. Encerrando...\n ");
        return 0;
    }

    else
    {


        int l, c;
        j->cristais = 0;
        if (fscanf(arquivo, "%d %d %d %d", &j->linhas, &j->colunas, &j->energia, &j->MetaCristais) != 4)
        {
            printf("Erro ao ler o cabecalho! Arquivo corrompido!\n");
            fclose(arquivo);
            return 0;
        }

        if ((j->linhas < 6) || (j->linhas > MAX_LINHAS) || (j->colunas < 8) || (j->colunas > MAX_COLUNAS))
        {
            printf("Dimensoes do mapa fora dos limites definidos!\n ");
            printf("MINIMO: 6x8  | MAXIMO: 20x40\n ");
            fclose(arquivo);
            return 0;
        }


        int conta_P = 0;
        int conta_S = 0;
        for(l = 0; l < j->linhas; l++)
        {  char linha[256];

            if (fscanf(arquivo, "%255s", linha) != 1 || (int)strlen(linha) != j->colunas)
            {
                printf("Linha %d do mapa ausente ou com tamanho errado!\n", l + 1);
                fclose(arquivo);
                return 0;
            }
         
            for(c = 0; c < j->colunas; c++)
            { if (strchr("#.PSCRAE", linha[c]) == NULL)
                {
                    printf("Simbolo invalido '%c' no mapa!\n", linha[c]);
                    fclose(arquivo);
                    return 0;
                }
              j->mapa[l][c] = linha[c];

                if (j->mapa[l][c] == 'P')
                {
                    conta_P++;
                    j->JogadorLinha = l;
                    j->JogadorColuna = c;
                    j->mapa[l][c] = '.';
                }

                if (j->mapa[l][c] == 'C')
                {
                    j->cristais++;
                }

                if (j->mapa[l][c] == 'S')
                {
                    conta_S++;
                }
            }
        }

        if ((conta_P != 1) || (conta_S != 1) || (j->MetaCristais > j->cristais))
        {
            printf("Mapa invalido!\n ");

            fclose(arquivo);
            return 0;
        }

        fclose(arquivo);
        return 1;
    }
}


void desenhar_mapa(Jogo *j)
{
    int l, c;

    for (l = 0; l < j->linhas; l++)
    {  
        
        for (c = 0; c < j->colunas; c++)
        {
            int x = c * 32;
            int y = l * 32;

            if (j->mapa[l][c] == '#')
            {
                DrawRectangle(x, y, 32, 32, COR_AGUA);
            }
            else
            {
                DrawRectangle(x, y, 32, 32, COR_AREIA);
            }

            
        }
    }
}
