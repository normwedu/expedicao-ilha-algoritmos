#include "jogador.h"
#include "jogo.h"

void iniciar_jogador(Jogador * jogador, Jogo *jogo)

{
    jogador->posicao_personagem.x = jogo->JogadorColuna * 40;
    jogador->posicao_personagem.y = jogo->JogadorLinha * 40;
    jogador -> cor =BLUE; //define a cor azul
    jogador->ultimaColuna = jogo->JogadorColuna;
    jogador->energia = ENERGIA;
jogador->ultimaLinha = jogo->JogadorLinha;
    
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

    int coluna = (int)(horizontalX + 20) / 40;
    int linha = (int)(verticalY + 20) / 40;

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
        40,
        40,
        BLUE
    );
}
