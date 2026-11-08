#ifndef EVENTOS_H
#define EVENTOS_H

#include "jogo.h"
#include "jogador.h"
//inclui as estrututras do jogo e jogador

void verificar_evento(Jogador *jogador, Jogo *jogo);
//função que verifica os eventos e aplica os efeitos

void desenhar_eventos(Jogo *jogo);
//função que desenha os eventos no mapa
#endif
