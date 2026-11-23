#include "jogador.h"
#include "jogo.h"
#include <raylib.h>
#include <stdio.h>

void iniciar_jogador(Jogador * jogador, Jogo *jogo)

{
    jogador->posicao_personagem.x = jogo->JogadorColuna * 32;
    jogador->posicao_personagem.y = jogo->JogadorLinha * 32;
    jogador -> cor =BLUE;
    jogador->ultimaColuna = jogo->JogadorColuna;
    jogador->energia = ENERGIA;
    jogador->ultimaLinha = jogo->JogadorLinha;
    jogador->reiniciar = 0;
    jogador->sair = 0;

}




static int posicao_valida(float x, float y, Jogo *jogo)
{
    int coluna_esquerda = (int)(x + 2) / 32;
    int coluna_direita = (int)(x + 29) / 32;

    int linha_superior = (int)(y + 2) / 32;
    int linha_inferior = (int)(y + 29) / 32;

    if (x < 0 || y < 0 ||
            x + 32 > 576 || y + 32 > 320)
    {
        return 0;
    }

    if (jogo->mapa[linha_superior][coluna_esquerda] == '#' ||
            jogo->mapa[linha_superior][coluna_direita] == '#' ||
            jogo->mapa[linha_inferior][coluna_esquerda] == '#' ||
            jogo->mapa[linha_inferior][coluna_direita] == '#')
    {
        return 0;
    }

    return 1;
}





void atualizar_jogador(Jogador *jogador, Jogo *jogo)
{
    float velocidade = 200.0f * GetFrameTime();
    float horizontalX = jogador->posicao_personagem.x;
    float verticalY = jogador->posicao_personagem.y;

    if (IsKeyDown(KEY_D))
        horizontalX += velocidade;
    else if (IsKeyDown(KEY_A))
        horizontalX -= velocidade;
    else if (IsKeyDown(KEY_S))
        verticalY += velocidade;
    else if (IsKeyDown(KEY_W))
        verticalY -= velocidade;

    if (IsKeyPressed(KEY_R))
    {
        jogador->reiniciar = 1;
        printf("Reiniciando.\n");
    }

    if (IsKeyPressed(KEY_Q))
        jogador->sair = 1;

    if (posicao_valida(horizontalX, jogador->posicao_personagem.y, jogo))
        jogador->posicao_personagem.x = horizontalX;

    if (posicao_valida(jogador->posicao_personagem.x, verticalY, jogo))
        jogador->posicao_personagem.y = verticalY;

    int coluna = (int)(jogador->posicao_personagem.x + 16) / 32;
    int linha = (int)(jogador->posicao_personagem.y + 16) / 32;

    if (coluna != jogador->ultimaColuna ||
            linha != jogador->ultimaLinha)
    {
        jogador->energia -= 1;
        jogador->ultimaColuna = coluna;
        jogador->ultimaLinha = linha;
    }
}


void desenhar_jogador(Jogador *jogador)

{
    DrawRectangle(
        (int)jogador->posicao_personagem.x,
        (int)jogador->posicao_personagem.y,
        32,
        32,
        BLUE
    );
}

