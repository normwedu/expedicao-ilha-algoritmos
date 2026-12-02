#ifndef EVENTOS_H
#define EVENTOS_H

#define HUD_ALTURA 84
#define COR_AREIA (Color){ 236, 214, 160, 255 }
#define COR_AGUA (Color){ 64, 156, 200, 255 }
#define COR_FUNDO (Color){ 18, 26, 38, 255 }
#include "jogo.h"
#include "jogador.h"
//inclui as estrututras do jogo e jogador

void verificar_evento(Jogador *jogador, Jogo *jogo);
//função que verifica os eventos e aplica os efeitos

void desenhar_eventos(Jogo *jogo);
//função que desenha os eventos no mapa

typedef enum
{
    TELA_MENU,
    TELA_JOGANDO,
    TELA_CONFIRMA_DESISTENCIA,
    TELA_CONFIRMA_REINICIO,
    TELA_VITORIA,
    TELA_DERROTA,
    TELA_DESISTENCIA
} Tela;

void telas_resetar_selecao(int padrao);
int desenhar_menu(const Jogo *jogo);
void desenhar_hud(const Jogador *jogador, const Jogo *jogo);
void desenhar_aviso_saida(const Jogo *jogo);
int desenhar_confirmacao(const char *titulo, const char *mensagem);   
int desenhar_tela_final(Tela tipo, const Jogador *jogador, const Jogo *jogo);
#endif
