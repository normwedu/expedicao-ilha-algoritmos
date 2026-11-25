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
    jogador->energia = ENERGIA;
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
    float passo_total = 200.0f * GetFrameTime();
    float horizontalX = jogador->posicao_personagem.x;
    float verticalY = jogador->posicao_personagem.y;
    float distancia_andada = 0;

    while (distancia_andada < passo_total)
    {
        float passo = fminf(1.0f, passo_total - distancia_andada);

        if (!posicao_valida(horizontalX + direcaoX * passo, verticalY + direcaoY * passo, jogo))
            break;

        horizontalX += direcaoX * passo;
        verticalY += direcaoY * passo;
        distancia_andada += passo;
    }

    if (distancia_andada < passo_total)
    {
        float resto = passo_total - distancia_andada;

        if (direcaoX != 0)
        {
            float alinhado = roundf(verticalY / TAMANHO) * TAMANHO;
            float diferenca = alinhado - verticalY;


            if (fabsf(diferenca) <= DISTANCIA_ALINHAMENTO &&
                    posicao_valida(horizontalX + direcaoX, alinhado, jogo))
                verticalY += copysignf(fminf(fabsf(diferenca), resto), diferenca);
        }
        else
        {
            float alinhado = roundf(horizontalX / TAMANHO) * TAMANHO;
            float diferenca = alinhado - horizontalX;

            if (fabsf(diferenca) <= DISTANCIA_ALINHAMENTO &&
                    posicao_valida(alinhado, verticalY + direcaoY, jogo))
                horizontalX += copysignf(fminf(fabsf(diferenca), resto), diferenca);
        }
            if (horizontalX == jogador->posicao_personagem.x && verticalY == jogador->posicao_personagem.y)
    {
        float proximoX = horizontalX + direcaoX;
        float proximoY = verticalY + direcaoY;

        if (proximoX < 0 || proximoY < 0 ||
                proximoX + TAMANHO > jogo->colunas * TAMANHO ||
                proximoY + TAMANHO > jogo->linhas * TAMANHO)
            jogo->mensagem = "Limite do mapa!";
        else
            jogo->mensagem = "Caminho bloqueado por uma parede!";

        jogo->tempoMensagem = 1.5f;
    }
    }
    jogador->posicao_personagem.x = horizontalX;
    jogador->posicao_personagem.y = verticalY;
}

void atualizar_jogador(Jogador *jogador, Jogo *jogo)
{
    float velocidade = 200.0f * GetFrameTime();
      float direcaoX = 0;
    float direcaoY = 0;

    if (IsKeyDown(KEY_D))  
        direcaoX = 1;

    else if (IsKeyDown(KEY_A))  
        direcaoX = -1;

    else if (IsKeyDown(KEY_S))
          direcaoY = 1;

        
    else if (IsKeyDown(KEY_W)) 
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
