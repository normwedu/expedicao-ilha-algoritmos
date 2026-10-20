
#ifndef JOGADOR_H
#define JOGADOR_H

#include "raylib.h" //inclusão do raylib no código

#define ENERGIA 40 //definição do quanto de energia que combinamos

typedef struct {
    Vector2 posicao_personagem; //guarda as coordenadas do personagem do jogador
    Color cor; //guarda a cor do personagem
} Jogador; //finaliza e guarda as infos do personagem

void iniciar_jogador(Jogador *jogador); //inicializa o jogador quando o jogo começa
void atualizar_jogador(Jogador *jogador); //atualiza conforme o jogo vai indo
void desenhar_jogador(Jogador *jogador); // desenha o quadrado azul



#endif 
