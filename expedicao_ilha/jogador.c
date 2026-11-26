#include "jogador.h"
#include "jogo.h"
#include <raylib.h>
#include <stdio.h>
#include <math.h>



#define TAMANHO 32 // o tamanho é tanto do personagem quanto dos quadradinhos do mapa
#define DISTANCIA_ALINHAMENTO 16 //é pra supostamente ajudar a não grudarmos nas quinas


void iniciar_jogador(Jogador * jogador, Jogo *jogo)

{
    jogador->posicao_personagem.x = jogo->JogadorColuna * TAMANHO;
    jogador->posicao_personagem.y = jogo->JogadorLinha * TAMANHO;
    jogador -> cor =BLUE;
    jogador->ultimaColuna = jogo->JogadorColuna;
    jogador->energia = jogo->energia;
    jogador->ultimaLinha = jogo->JogadorLinha;
    jogador->reiniciar = 0;
    jogador->sair = 0;
    jogador->energia_inicial = jogador->energia;
    jogador->passos = 0;
    jogador->armadilhas = 0;
    jogador->eventos = 0;
    jogador->recargas = 0;
    jogador->energia_perdida = 0;
    jogador->energia_recuperada = 0;
    jogador->tempo = 0;

}


static int posicao_valida(float x, float y, Jogo *jogo)
{
int coluna_esquerda = (int)x / TAMANHO;
int coluna_direita = (int)(x + TAMANHO - 1) / TAMANHO;

int linha_superior = (int)y / TAMANHO;
int linha_inferior = (int)(y + TAMANHO - 1) / TAMANHO;

    if (x < 0 || y < 0 ||
            x + TAMANHO > jogo -> colunas * TAMANHO||
            y + TAMANHO > jogo -> linhas * TAMANHO)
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


static void mover_jogador(Jogador *jogador, Jogo *jogo, float direcaoX, float direcaoY)
{
      float horizontalX = jogador->posicao_personagem.x + direcaoX * TAMANHO;
        float verticalY = jogador->posicao_personagem.y + direcaoY * TAMANHO;
      if (horizontalX < 0 || verticalY < 0 ||
            horizontalX + TAMANHO > jogo->colunas * TAMANHO ||
            verticalY + TAMANHO > jogo->linhas * TAMANHO)
    {
        jogo->mensagem = "Limite do mapa!";
        jogo->tempoMensagem = 1.5f;
        return;
    }

    if (!posicao_valida(horizontalX, verticalY, jogo))
    {
        jogo->mensagem = "Caminho bloqueado por uma parede!";
        jogo->tempoMensagem = 1.5f;
        return;
    }
    jogador->posicao_personagem.y = verticalY;
        jogador->posicao_personagem.x = horizontalX;
}

void atualizar_jogador(Jogador *jogador, Jogo *jogo)
{
      float direcaoX = 0;
    float direcaoY = 0;

    if (IsKeyPressed(KEY_D))  
        direcaoX = 1;

    else if (IsKeyPressed(KEY_A))  
        direcaoX = -1;

    else if (IsKeyPressed(KEY_S))
          direcaoY = 1;

        
    else if (IsKeyPressed(KEY_W)) 
        direcaoY = -1;

     if (direcaoX != 0 || direcaoY != 0)
        mover_jogador(jogador, jogo, direcaoX, direcaoY);
     

    if (IsKeyPressed(KEY_R))
    {
        jogador->reiniciar = 1;
        printf("Reiniciando.\n");
    }

    if (IsKeyPressed(KEY_Q))
        jogador->sair = 1;

    int coluna = (int)(jogador->posicao_personagem.x + TAMANHO / 2) / TAMANHO;
    int linha = (int)(jogador->posicao_personagem.y  + TAMANHO / 2) / TAMANHO;

    if (coluna != jogador->ultimaColuna ||
            linha != jogador->ultimaLinha)
    {
        jogador->energia -= 1;
        jogador->energia_perdida += 1;
        jogador->passos++;
        jogador->ultimaColuna = coluna;
        jogador->ultimaLinha = linha;
    }
}


void desenhar_jogador(Jogador *jogador)

{
    DrawRectangle(
        (int)jogador->posicao_personagem.x,
        (int)jogador->posicao_personagem.y,
        TAMANHO,
        TAMANHO,
        BLUE
    );
}
