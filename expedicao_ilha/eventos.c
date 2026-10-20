
#include "eventos.h"
#include "raylib.h"

void verificar_evento(Jogador *jogador, Jogo *jogo)
{
    int coluna = (int)(jogador->posicao_personagem.x + 20) / 40;
    int linha = (int)(jogador->posicao_personagem.y + 20) / 40;

    if (linha < 0 || linha >= 10 ||
        coluna < 0 || coluna >= 18)
    {
        return;
    }

    char evento = jogo->mapa[linha][coluna];

    if (evento == 'C')
    {
        jogo->cristais_coletados++;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'R')
    {
        jogador->energia += 9;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'A')
    {
        jogador->energia -= 5;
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
            int x = coluna * 40;
            int y = linha * 40;

            if (jogo->mapa[linha][coluna] == 'C')
            {
                DrawCircle(x + 20, y + 20, 8, GOLD);
            }
            else if (jogo->mapa[linha][coluna] == 'R')
            {
                DrawRectangle(x, y, 40, 40, GREEN);
            }
            else if (jogo->mapa[linha][coluna] == 'A')
            {
                DrawRectangle(x, y, 40, 40, RED);
            }
            else if (jogo->mapa[linha][coluna] == 'E')
            {
                DrawCircleLines(x + 20, y + 20, 15, PURPLE);
            }
        }
    }
}

