
#ifndef JOGADOR_H
#define JOGADOR_H

#include "raylib.h" //inclusão do raylib no código

#define ENERGIA 40 //definição do quanto de energia que combinamos

typedef struct {
    Vector2 posicao_personagem; //guarda as coordenadas do personagem do jogador
    Color cor; //guarda a cor do personagem
} Jogador; //finaliza e guarda as infos do personagem

#endif // jogador
