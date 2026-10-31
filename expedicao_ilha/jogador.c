#include "jogador.h"
#include "jogo.h"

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
  void atualizar_jogador(Jogador *jogador, Jogo *jogo)
{
    
    float velocidade = 200.0f * GetFrameTime();

    float horizontalX = jogador->posicao_personagem.x;
    float verticalY = jogador->posicao_personagem.y;

  if (IsKeyDown(KEY_D))
{
    horizontalX += velocidade;
}
else if (IsKeyDown(KEY_A))
{
    horizontalX -= velocidade;
}
else if (IsKeyDown(KEY_S))
{
    verticalY += velocidade;
}
else if (IsKeyDown(KEY_W))
{
    verticalY -= velocidade;
}
    if (IsKeyPressed(KEY_R))
{
    jogador->reiniciar = 1;
}

if (IsKeyPressed(KEY_Q))
{
    jogador->sair = 1;
}
    
    int coluna = (int)(horizontalX + 16) / 32;
    int linha = (int)(verticalY + 16) / 32;

    if (linha >= 0 && linha < 10 &&
    coluna >= 0 && coluna < 18 &&
    jogo->mapa[linha][coluna] != '#')
{
    jogador->posicao_personagem.x = horizontalX;
    jogador->posicao_personagem.y = verticalY;

    if (coluna != jogador->ultimaColuna ||
        linha != jogador->ultimaLinha)
    {
      jogador->energia -= 1;

        jogador->ultimaColuna = coluna;
        jogador->ultimaLinha = linha;
    }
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
