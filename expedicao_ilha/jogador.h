
#ifndef JOGADOR_H
#define JOGADOR_H

#include "raylib.h" //inclusão do raylib no código
#include "jogo.h"

#define ENERGIA 40 //definição do quanto de energia que combinamos

typedef struct {
    Vector2 posicao_personagem; //guarda as coordenadas do personagem do jogador
    Color cor; //guarda a cor do personagem
  int energia;
    int ultimaColuna;
    int ultimaLinha;
int reiniciar;
int sair;

} Jogador; //finaliza e guarda as infos do personagem

void iniciar_jogador(Jogador *jogador, Jogo *jogo);
void atualizar_jogador(Jogador *jogador, Jogo *jogo);
void desenhar_jogador(Jogador *jogador);



#endif 
