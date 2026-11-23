#include "jogo.h"
#include "jogador.h"
#include "eventos.h"
#include <raylib.h>
#include <stdio.h>

int main ()
{
    Jogo j;
    Jogador jogador;

    InitWindow(576, 320, "Expedição na Ilha dos Algoritmos");
    SetTargetFPS(30);

    if (carregar_mapa("mapa1.txt", &j))
    {
        iniciar_jogador(&jogador, &j);
    }
    else
    {
        CloseWindow();
        printf("Mapa com falha! Encerrando...\n");
        return 1;
    }

    while(!WindowShouldClose())
    {
        atualizar_jogador(&jogador, &j);
        if (jogador.sair == 1)
        {
            break;
        }
        if (jogador.reiniciar == 1)
        {
            if (carregar_mapa("mapa1.txt", &j))
            {
                iniciar_jogador(&jogador, &j);
            }
            else
            {
                printf("Erro ao reiniciar o mapa!\n");
                break;
            }
        }
        verificar_evento(&jogador, &j);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        desenhar_mapa(&j);
        desenhar_eventos(&j);
        desenhar_jogador(&jogador);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
