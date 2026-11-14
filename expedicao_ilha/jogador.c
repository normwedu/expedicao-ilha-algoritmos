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
    int coluna_esquerda = (int)(x + 6) / 32;
    int coluna_direita = (int)(x + 26) / 32;

    int linha_superior = (int)(y + 6) / 32;
    int linha_inferior = (int)(y + 26) / 32;

    if (x + 6 < 0 || y + 6 < 0 ||
        x + 26 >= 576 || y + 26 >= 320)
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
    {
        jogador->sair = 1;
    }

    float distanciaX = horizontalX - jogador->posicao_personagem.x;
    float distanciaY = verticalY - jogador->posicao_personagem.y;

    int passos = (int)(velocidade / 2.0f) + 1;

    for (int i = 0; i < passos; i++)
    {
        float novoX = jogador->posicao_personagem.x + distanciaX / passos;
        float novoY = jogador->posicao_personagem.y + distanciaY / passos;

        if (posicao_valida(novoX, jogador->posicao_personagem.y, jogo))
            jogador->posicao_personagem.x = novoX;

        if (posicao_valida(jogador->posicao_personagem.x, novoY, jogo))
            jogador->posicao_personagem.y = novoY;
    }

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

{    DrawRectangle(
        (int)jogador->posicao_personagem.x,
        (int)jogador->posicao_personagem.y,
        32,
        32,
        BLUE
    );
}

