#include "jogo.h"
#include "jogador.h"
#include "eventos.h"
#include <raylib.h>
#include <stdio.h>
#include <string.h>

static int arquivo_mapa_valido(const char *nome)
{
    FILE *arquivo = fopen(nome, "r");
    char linha[256];
    int linhas, colunas, energia, meta, l, c, ch;

    if (arquivo == NULL)
        return 1;

    if (fscanf(arquivo, "%d %d %d %d", &linhas, &colunas, &energia, &meta) != 4)
    {
        fclose(arquivo);
        return 1; 
    }

    while ((ch = fgetc(arquivo)) != '\n' && ch != EOF)
        ;

    for (l = 0; l < linhas; l++)
    {
        if (fgets(linha, sizeof(linha), arquivo) == NULL)
        {
            printf("Mapa incompleto!\n");
            fclose(arquivo);
            return 0;
        }
        linha[strcspn(linha, "\r\n")] = '\0';

        if ((int)strlen(linha) != colunas)
        {
            printf("Linha %d do mapa com tamanho errado!\n", l + 1);
            fclose(arquivo);
            return 0;
        }

        for (c = 0; c < colunas; c++)
        {
            if (strchr("#.PSCRAE", linha[c]) == NULL)
            {
                printf("Simbolo invalido '%c' no mapa!\n", linha[c]);
                fclose(arquivo);
                return 0;
            }
        }
    }

    fclose(arquivo);
    return 1;
}


static int nova_partida(Jogo *j, Jogador *jogador)
{
       if (!arquivo_mapa_valido("mapa1.txt") || !carregar_mapa("mapa1.txt", j))
    {
        return 0;
    }
    j->totalCristais = j->cristais;
    j->cristais = 0;
    j->venceu = 0;
    j->avisoSaida = 0;
    j->tempoMensagem = 0;
    iniciar_jogador(jogador, j);
    return 1;
}

static void desenhar_jogo(Jogo *j, Jogador *jogador)
{
    desenhar_mapa(j);
    desenhar_eventos(j);
    desenhar_jogador(jogador);
    desenhar_aviso_saida(j);
    desenhar_hud(jogador, j);
}

static Tela ir_para(Tela nova, int selecao_padrao)
{
    telas_resetar_selecao(selecao_padrao);
    return nova;
}


int main ()
{
    Jogo j;
    Jogador jogador;
    Tela tela = TELA_MENU;
    Tela tela_anterior = TELA_MENU;
    int fechar = 0;
    int esperar_soltar = 0;
    int resposta;
    InitWindow(576, 320 + HUD_ALTURA, "Expedição na Ilha dos Algoritmos");
    SetTargetFPS(30);
    SetExitKey(KEY_NULL);
    if (arquivo_mapa_valido("mapa1.txt") && carregar_mapa("mapa1.txt", &j))
    {
        iniciar_jogador(&jogador, &j);
    }
    else
    {
        CloseWindow();
        printf("Mapa com falha! Encerrando...\n");
        return 1;
    }

   while(!fechar && !WindowShouldClose())
    {
        if (tela == TELA_JOGANDO)
        {
            if (!IsKeyDown(KEY_W) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_D))
            {
                esperar_soltar = 0;
            }
            if (!esperar_soltar)
            {
                atualizar_jogador(&jogador, &j);
            }
            if (jogador.sair == 1)
            {
                tela = ir_para(TELA_CONFIRMA_DESISTENCIA, 1);
            }
            if (jogador.reiniciar == 1)
            {
                tela = ir_para(TELA_CONFIRMA_REINICIO, 1);
            }
            jogador.sair = 0;
            jogador.reiniciar = 0;
            verificar_evento(&jogador, &j);
            jogador.tempo += GetFrameTime();
            if (j.avisoSaida > 0)
            {
                j.avisoSaida -= GetFrameTime();
            }
            if (j.tempoMensagem > 0)
            {
                j.tempoMensagem -= GetFrameTime();
            }
                       if (j.venceu == 1)
            {
                tela = ir_para(TELA_VITORIA, 0);
            }
            else if (jogador.energia <= 0)
            {
                jogador.energia = 0;
                tela = ir_para(TELA_DERROTA, 0);
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
if (tela == TELA_MENU)
        {
            resposta = desenhar_menu(&j);
            if (resposta == 0 && nova_partida(&j, &jogador))
            {
                tela = TELA_JOGANDO;
            }
            else if (resposta >= 0)
            {
                fechar = 1;
            }
        }
        else if (tela == TELA_JOGANDO)
        {
            desenhar_jogo(&j, &jogador);
        }
        else if (tela == TELA_CONFIRMA_DESISTENCIA)
        {
            desenhar_jogo(&j, &jogador);
            resposta = desenhar_confirmacao("Desistir?", "Você quer mesmo desistir da expedição?");
            if (resposta == 1)
            {
                tela = ir_para(TELA_DESISTENCIA, 0);
            }
            else if (resposta == 0)
            {
                tela = TELA_JOGANDO;
            }
        }
        else if (tela == TELA_CONFIRMA_REINICIO)
        {
            desenhar_jogo(&j, &jogador);
            resposta = desenhar_confirmacao("Reiniciar?", "Quer reiniciar todo o jogo? O progresso será perdido.");
            if (resposta == 1)
            {
                if (nova_partida(&j, &jogador))
                {
                    tela = TELA_JOGANDO;
                }
                else
                {
                    printf("Erro ao reiniciar o mapa!\n");
                    fechar = 1;
                }
            }
            else if (resposta == 0)
            {
                tela = TELA_JOGANDO;
            }
        }
        else
        {
            resposta = desenhar_tela_final(tela, &jogador, &j);
            if (resposta == 2)
            {
                fechar = 1;
            }
            else if (resposta >= 0)
            {
                if (nova_partida(&j, &jogador))
                {
                    tela = (resposta == 0) ? TELA_JOGANDO : ir_para(TELA_MENU, 0);
                }
                else
                {
                    fechar = 1;
                }
            }
        }

        EndDrawing();

        if (tela == TELA_JOGANDO && tela_anterior != TELA_JOGANDO)
        {
            esperar_soltar = 1;
        }
        tela_anterior = tela;
    }

    CloseWindow();
    return 0;
}
