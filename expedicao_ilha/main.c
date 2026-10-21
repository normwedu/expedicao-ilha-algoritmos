#include "jogo.h"
#include "jogador.h"
#include "eventos.h"
#include <raylib.h>
#include <stdio.h>

int main () {
Jogo j;

if (carregar_mapa("mapa1.txt", &j)) {
printf("Mapa carregado com sucesso!\n ");
printf("Posição atual do jogador: [%d][%d]\n ", j.JogadorLinha, j.JogadorColuna);
printf("Total de cristais: %d\n ", j.cristais);
} else {
printf("Mapa com falha!\n ");
return 1;
}

return 0;
}
