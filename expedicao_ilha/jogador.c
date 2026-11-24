#include "jogador.h"
#include "jogo.h"
#include <raylib.h>
#include <stdio.h>
#include <math.h>



#define TAMANHO 32 // o tamanho é tanto do personagem quanto dos quadradinhos do mapa
#define MARGEM 4
#define DISTANCIA_ALINHAMENTO 14 //é pra supostamente ajudar a não grudarmos nas quinas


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

}


static int posicao_valida(float x, float y, Jogo *jogo)
{
    int coluna_esquerda = (int)(x + MARGEM) / TAMANHO;
    int coluna_direita = (int)(x + TAMANHO - MARGEM - 1) / TAMANHO;

    int linha_superior = (int)(y + MARGEM) / TAMANHO;
    int linha_inferior = (int)( y + TAMANHO - MARGEM - 1) / TAMANHO;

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


static void mover_jogador(Jogador *jogador, Jogo *jogo, float deslocamentoX, float deslocamentoY)
{
    float passo_total = fabsf(deslocamentoX) + fabsf(deslocamentoY);
    float direcaoX = (deslocamentoX > 0) - (deslocamentoX < 0);
    float direcaoY = (deslocamentoY > 0) - (deslocamentoY < 0);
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
        float base, alvo, menor_diferenca, diferenca;
        int i;

        if (direcaoX != 0)
        {

            base = floorf(verticalY / TAMANHO) * TAMANHO;
            alvo = verticalY;
            menor_diferenca = DISTANCIA_ALINHAMENTO + 1;

            for (i = 0; i < 2; i++)
            {
                float candidato = base + i * TAMANHO;
                diferenca = fabsf(candidato - verticalY);

                if (diferenca <= DISTANCIA_ALINHAMENTO && diferenca < menor_diferenca &&
                        posicao_valida(horizontalX, candidato, jogo) &&
                        posicao_valida(horizontalX + direcaoX, candidato, jogo))
                {
                    menor_diferenca = diferenca;
                    alvo = candidato;
                }
            }

            if (alvo != verticalY)
            {
                float novoY = verticalY + copysignf(fminf(menor_diferenca, resto), alvo - verticalY);

                if (posicao_valida(horizontalX, novoY, jogo))
                    verticalY = novoY;
            }
        }
        else
        {
            base = floorf(horizontalX / TAMANHO) * TAMANHO;
            alvo = horizontalX;
            menor_diferenca = DISTANCIA_ALINHAMENTO + 1;

            for (i = 0; i < 2; i++)
            {
                float candidato = base + i * TAMANHO;
                diferenca = fabsf(candidato - horizontalX);

                if (diferenca <= DISTANCIA_ALINHAMENTO && diferenca < menor_diferenca &&
                        posicao_valida(candidato, verticalY, jogo) &&
                        posicao_valida(candidato, verticalY + direcaoY, jogo))
                {
                    menor_diferenca = diferenca;
                    alvo = candidato;
                }
            }

            if (alvo != horizontalX)
            {
                float novoX = horizontalX + copysignf(fminf(menor_diferenca, resto), alvo - horizontalX);

                if (posicao_valida(novoX, verticalY, jogo))
                    horizontalX = novoX;
            }
        }
    }

    jogador->posicao_personagem.x = horizontalX;
    jogador->posicao_personagem.y = verticalY;
}

void atualizar_jogador(Jogador *jogador, Jogo *jogo)
{
    float velocidade = 200.0f * GetFrameTime();

    if (IsKeyDown(KEY_D))
        mover_jogador(jogador, jogo, velocidade, 0);
    else if (IsKeyDown(KEY_A))
        mover_jogador(jogador, jogo, -velocidade, 0);
    else if (IsKeyDown(KEY_S))
        mover_jogador(jogador, jogo, 0, velocidade);
    else if (IsKeyDown(KEY_W))
        mover_jogador(jogador, jogo, 0, -velocidade);

    if (IsKeyPressed(KEY_R))
    {
        jogador->reiniciar = 1;
        printf("Reiniciando.\n");
    }

    if (IsKeyPressed(KEY_Q))
        jogador->sair = 1;

    int coluna = (int)(jogador->posicao_personagem.x + 16) / TAMANHO;
    int linha = (int)(jogador->posicao_personagem.y + 16) / TAMANHO;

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
        TAMANHO,
        TAMANHO,
        BLUE
    );
}
