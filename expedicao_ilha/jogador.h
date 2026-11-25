
#ifndef JOGADOR_H
#define JOGADOR_H
#include "raylib.h"
#include "jogo.h"

#define ENERGIA 40

typedef struct {
    Vector2 posicao_personagem;
    Color cor;
    int energia;
    int ultimaColuna;
    int ultimaLinha;
    int energia_inicial;
    int passos;
    int armadilhas;
    int eventos;
    int recargas;
    int energia_perdida;
    int energia_recuperada;
    float tempo;

int reiniciar;
int sair;
} Jogador;

void iniciar_jogador(Jogador *jogador, Jogo *jogo);
void atualizar_jogador(Jogador *jogador, Jogo *jogo);
void desenhar_jogador(Jogador *jogador);

#endif
