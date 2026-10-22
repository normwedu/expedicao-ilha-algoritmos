#ifndef JOGO_H
#define JOGO_H

typedef struct {
char mapa[10][18];
int i, j;
int JogadorLinha;
int JogadorColuna;
int cristais;
}Jogo;

int carregar_mapa(const char *nome_arquivo, Jogo *j);
void desenhar_mapa(Jogo *j);

#endif
