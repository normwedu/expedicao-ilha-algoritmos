#include "eventos.h"
#include "raylib.h"


void verificar_evento(Jogador *jogador, Jogo *jogo)
{
    int coluna_esquerda = (int)jogador->posicao_personagem.x / 32;
    int coluna_direita = (int)(jogador->posicao_personagem.x + 31) / 32;
    int linha_superior = (int)jogador->posicao_personagem.y / 32;
    int linha_inferior = (int)(jogador->posicao_personagem.y + 31) / 32;
    int l, c;

    for (l = linha_superior; l <= linha_inferior; l++)
    {
        for (c = coluna_esquerda; c <= coluna_direita; c++)
        {
            if (jogo->mapa[l][c] == 'A')
            {
                jogador->energia -= 5;
                jogo->mapa[l][c] = '.';
            }
        }
    }

    int coluna = (int)(jogador->posicao_personagem.x + 16) / 32;
    int linha = (int)(jogador->posicao_personagem.y + 16) / 32;
    if (linha < 0 || linha >= 10 ||
            coluna < 0 || coluna >= 18)
    {
        return;
    }
    char evento = jogo->mapa[linha][coluna];
    if (evento == 'C')
    {
        jogo->cristais++;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'R')
    {
        jogador->energia += 9;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'E')
    {
        jogador->energia -= 8;
        jogo->mapa[linha][coluna] = '.';
    }
}

void desenhar_eventos(Jogo *jogo)
{
    int linha, coluna;
    for (linha = 0; linha < 10; linha++)

    {
        for (coluna = 0; coluna < 18; coluna++)

        {
            int x = coluna * 32;
            int y = linha * 32;

            if (jogo->mapa[linha][coluna] == 'C')
            {
                DrawCircle(x + 16, y + 16, 8, GOLD);
            }
            else if (jogo->mapa[linha][coluna] == 'R')
            {
                DrawRectangle(x, y, 32, 32, GREEN);
            }
            else if (jogo->mapa[linha][coluna] == 'A')
            {
                DrawRectangle(x, y, 32, 32, RED);
            }
            else if (jogo->mapa[linha][coluna] == 'E')
            {
                DrawCircleLines(x + 16, y + 16, 10, PURPLE);
                DrawCircleLines(x + 16, y + 16, 9, PURPLE);
                DrawCircleLines(x + 16, y + 16, 8, PURPLE);
                DrawCircleLines(x + 16, y + 16, 7, PURPLE);
            }

        }
    }
}
