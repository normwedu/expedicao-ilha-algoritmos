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
                 jogador->energia_perdida += 5;
                jogador->armadilhas++;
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
         jogador->energia_recuperada += 9;
        jogador->recargas++;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'E')
    {
        jogador->energia -= 8;
         jogador->energia_perdida += 8;
        jogador->eventos++;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'S')
    {
        if (jogo->cristais >= jogo->MetaCristais)
        {
            jogo->venceu = 1;
        }
        else
        {
            jogo->avisoSaida = 2.5f;
        }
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
            else if (jogo->mapa[linha][coluna] == 'S')
            {
                int qi, qj;
                for (qi = 0; qi < 4; qi++)
                {
                    for (qj = 0; qj < 4; qj++)
                    {
                        DrawRectangle(x + qj * 8, y + qi * 8, 8, 8,
                                      ((qi + qj) % 2 == 0) ? BLACK : WHITE);
                    }
                }
            }
