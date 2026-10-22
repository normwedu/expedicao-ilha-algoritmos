#include "jogo.h"
#include "jogador.h"
#include "eventos.h"
#include <raylib.h>
#include <stdio.h>

int main () {
Jogo j;
Jogador jogador;

InitWindow(576, 320, "Expedição na Ilha dos Algoritmos");
SetTargetFPS(30);

if (carregar_mapa("mapa1.txt", &j)) {
iniciar_jogador(&jogador, &j);
} else {
CloseWindow();
printf("Mapa com falha! Encerrando...\n");
return 1;
}

while(!WindowShouldClose()) {
BeginDrawing();
ClearBackground(RAYWHITE);
desenhar_mapa(&j);
EndDrawing();
}

CloseWindow();
return 0;
}
