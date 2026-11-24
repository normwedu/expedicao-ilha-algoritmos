#include "eventos.h"
#include "raylib.h"


void verificar_evento(Jogador *jogador, Jogo *jogo)
{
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
                DrawCircleLines(x + 16, y + 16, 16, PURPLE);
                DrawCircleLines(x + 16, y + 16, 15, PURPLE);
                DrawCircleLines(x + 16, y + 16, 14, PURPLE);
                DrawCircleLines(x + 16, y + 16, 13, PURPLE);
            }

        }
    }
}
