
#ifndef JOGADOR_H //verifica se o jogador_h ainda nao foi definido
#define JOGADOR_H  
//define o mesmo.
#include "raylib.h" //inclusão do raylib no código
#include "jogo.h"

#define ENERGIA 40 
//definição do quanto de energia que combinamos
//declaração de uma estrutura
typedef struct {
    Vector2 posicao_personagem; //guarda as coordenadas do personagem do jogador
    Color cor; //guarda a cor do personagem
  int energia;
    int ultimaColuna;
    int ultimaLinha;

//todos acima armazenam a ultima info do jogador (quanto de energia tem, ultima linha, coluna...
int reiniciar;
int sair;
//variaveis responsaveis paor indicar se o jogador reiniciou ou saiu do jogo.

} Jogador; //finaliza e guarda as infos do personagem

void iniciar_jogador(Jogador *jogador, Jogo *jogo);
void atualizar_jogador(Jogador *jogador, Jogo *jogo);
void desenhar_jogador(Jogador *jogador);

//declaração das funções responsaveis por fazer nosso personagem funcionar.

#endif 
