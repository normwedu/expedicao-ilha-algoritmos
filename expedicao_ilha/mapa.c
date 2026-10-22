#include <stdio.h>
#include "jogo.h"
#include <raylib.h>

int carregar_mapa(const char *nome_arquivo, Jogo *j) {

FILE *arquivo = fopen(nome_arquivo, "r");

if (arquivo == NULL) {
printf("Erro ao abrir o arquivo. Encerrando...\n ");
return 0;
} else {

int l, c;
j->cristais = 0;

for(l = 0; l < 10; l++) {
for(c = 0; c < 18; c++) {
fscanf(arquivo, " %c", &j->mapa[l][c]);

if (j->mapa[l][c] == 'P') {
j->JogadorLinha = l;
j->JogadorColuna = c;
}

if (j->mapa[l][c] == 'C') {
j->cristais++;
}
}
}

fclose(arquivo);
}

return 1;
}

void desenhar_mapa(Jogo *j) {
    int l, c;

for (l = 0; l < 10; l++) {
for (c = 0; c < 18; c++) {
int x = c * 32;
int y = l * 32;

if (j->mapa[l][c] == '#') {
DrawRectangle(x, y, 32, 32, DARKGRAY);
} else {
DrawRectangle(x, y, 32, 32, LIGHTGRAY);
}
}
}
}
