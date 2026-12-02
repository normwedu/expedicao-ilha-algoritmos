#include "eventos.h"
#include "raylib.h"
#include <math.h>

void verificar_evento(Jogador *jogador, Jogo *jogo)
{
    int coluna_esquerda = (int)jogador->posicao_personagem.x / 32;
    int coluna_direita = (int)(jogador->posicao_personagem.x + 31) / 32;
    int linha_superior = (int)jogador->posicao_personagem.y / 32;
    int linha_inferior = (int)(jogador->posicao_personagem.y + 31) / 32;
    int l, c;

    for (l = linha_superior; l <= linha_inferior; l++)
    {
        for (c = coluna_esquerda; c <= coluna_direita; c++)
        {
            if (jogo->mapa[l][c] == 'A')
            {
                jogador->energia -= 5;
                jogador->energia_perdida += 5;
                jogador->armadilhas++;
                jogo->mensagem = "Armadilha! -5 de energia";
                jogo->tempoMensagem = 2.0f;
                jogo->mapa[l][c] = '.';
            }
        }
    }

    int coluna = (int)(jogador->posicao_personagem.x + 16) / 32;
    int linha = (int)(jogador->posicao_personagem.y + 16) / 32;
    if (linha < 0 || linha >= jogo->linhas ||
            coluna < 0 || coluna >= jogo->colunas)
    {
        return;
    }
    char evento = jogo->mapa[linha][coluna];
    if (evento == 'C')
    {
        jogo->cristais++;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'R')
    {
        jogador->energia += 9;
        jogador->energia_recuperada += 9;
        jogador->recargas++;
        jogo->mensagem = "Recarga! +9 de energia";
        jogo->tempoMensagem = 2.0f;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'E')
    {
        jogador->energia -= 8;
        jogador->energia_perdida += 8;
        jogador->eventos++;
        jogo->mensagem = "Evento! -8 de energia";
        jogo->tempoMensagem = 2.0f;
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'S')
    {
        if (jogo->cristais >= jogo->MetaCristais)
        {
            jogo->venceu = 1;
        }
        else
        {
            jogo->avisoSaida = 2.5f;
        }
    }
}

void desenhar_eventos(Jogo *jogo)
{
    int linha, coluna;
    for (linha = 0; linha < jogo->linhas; linha++)
    {
        for (coluna = 0; coluna < jogo->colunas; coluna++)
        {
            int x = coluna * 32;
            int y = linha * 32;
            if (jogo -> mapa [linha][coluna] == '#')
                DrawRectangle(x, y, 32, 32, COR_AGUA);
            else
                DrawRectangle(x, y, 32, 32, COR_AREIA);

            if (jogo->mapa[linha][coluna] == 'C')
            {
                DrawCircle(x + 16, y + 16, 8, GOLD);
                DrawCircleLines(x + 16, y + 16, 8, (Color){ 150, 100, 0, 255 });
            }
            else if (jogo->mapa[linha][coluna] == 'R')
            {
                DrawRectangle(x, y, 32, 32, GREEN);
            }
            else if (jogo->mapa[linha][coluna] == 'A')
            {
                DrawRectangle(x, y, 32, 32, RED);
            }
            else if (jogo->mapa[linha][coluna] == 'E')
            {
                DrawCircleLines(x + 16, y + 16, 10, PURPLE);
                DrawCircleLines(x + 16, y + 16, 9, PURPLE);
                DrawCircleLines(x + 16, y + 16, 8, PURPLE);
                DrawCircleLines(x + 16, y + 16, 7, PURPLE);
            }
            else if (jogo->mapa[linha][coluna] == 'S')
            {
                int qi, qj;
                for (qi = 0; qi < 4; qi++)
                {
                    for (qj = 0; qj < 4; qj++)
                    {
                        DrawRectangle(x + qj * 8, y + qi * 8, 8, 8,
                                      ((qi + qj) % 2 == 0) ? BLACK : WHITE);
                    }
                }
            }
        }
    }
}
static int selecao = 0;

void telas_resetar_selecao(int padrao)
{
    selecao = padrao;
}

static void texto_centro(const char *texto, int cx, int y, int tamanho, Color cor)
{
    DrawText(texto, cx - MeasureText(texto, tamanho) / 2, y, tamanho, cor);
}

static int desenhar_botoes(const char *rotulos[], int n, int x0, int y0,
                           int w, int h, int espaco, int horiz)
{
    int i, ativado = -1;

    if (IsKeyPressed(horiz ? KEY_D : KEY_S) || IsKeyPressed(horiz ? KEY_RIGHT : KEY_DOWN))
        selecao = (selecao + 1) % n;
    if (IsKeyPressed(horiz ? KEY_A : KEY_W) || IsKeyPressed(horiz ? KEY_LEFT : KEY_UP))
        selecao = (selecao + n - 1) % n;
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        ativado = selecao;

    for (i = 0; i < n; i++)
    {
        Rectangle r = { x0 + (horiz ? i * (w + espaco) : 0), y0 + (horiz ? 0 : i * (h + espaco)), w, h };

        if (CheckCollisionPointRec(GetMousePosition(), r) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            ativado = i;

        DrawRectangleRec(r, i == selecao ? (Color)
        {
            60, 110, 170, 255
        } : (Color)
        {
            36, 50, 68, 255
        });
        DrawRectangleLinesEx(r, 2, i == selecao ? GOLD : GRAY);
        texto_centro(rotulos[i], r.x + w / 2, r.y + h / 2 - 10, 20, i == selecao ? WHITE : LIGHTGRAY);
    }
    return ativado;
}

int desenhar_menu(const Jogo *jogo)
{
    const char *rotulos[2] = { "Entrar no jogo", "Sair do jogo" };
    int cx = GetScreenWidth() / 2, h = GetScreenHeight();

    texto_centro("EXPEDIÇÃO NA", cx, h / 2 - 160, 28, LIGHTGRAY);
    texto_centro("ILHA DOS ALGORITMOS", cx, h / 2 - 130, 36, GOLD);
    texto_centro(TextFormat("Colete %d cristais e encontre a saída antes que a energia acabe!",
                            jogo->MetaCristais), cx, h / 2 - 76, 16, RAYWHITE);
    texto_centro("W/S ou setas: escolher   |   ENTER: confirmar", cx, h - 74, 14, GRAY);
    texto_centro("No jogo:  W A S D mover   |   Q desistir   |   R reiniciar", cx, h - 50, 14, GRAY);

    return desenhar_botoes(rotulos, 2, cx - 120, h / 2 - 40, 240, 44, 14, 0);
}

void desenhar_hud(const Jogador *jogador, const Jogo *jogo)
{
    int y = GetScreenHeight() - HUD_ALTURA;
    int energia = jogador->energia > 0 ? jogador->energia : 0;
    float prop = fminf((float)energia / jogador->energia_inicial, 1.0f);
    Color cor_barra = prop > 0.5f ? GREEN : prop > 0.25f ? ORANGE : RED;

    DrawRectangle(0, y, GetScreenWidth(), HUD_ALTURA, COR_FUNDO);
    DrawRectangle(0, y, GetScreenWidth(), 2, GRAY);

    DrawCircle(24, y + 20, 8, GOLD);
    DrawText(TextFormat("Cristais: %d / %d", jogo->cristais, jogo->MetaCristais), 40, y + 11, 20,
             jogo->cristais >= jogo->MetaCristais ? GREEN : RAYWHITE);

    DrawText(TextFormat("Energia: %d", energia), 232, y + 11, 20, RAYWHITE);
    DrawRectangle(366, y + 11, 190, 20, (Color)
    {
        50, 60, 75, 255
    });
    DrawRectangle(366, y + 11, (int)(190 * prop), 20, cor_barra);
    DrawRectangleLines(366, y + 11, 190, 20, GRAY);

    if (jogo->tempoMensagem > 0)
        DrawText(jogo->mensagem, 12, y + 38, 14, GOLD);
    else
    {
        DrawText("W A S D mover   |   R reiniciar   |   Q desistir", 12, y + 38, 12, GRAY);
    }
    DrawText(TextFormat("Turnos: %d", jogador->passos), 440, y + 36, 18, RAYWHITE);  
    DrawText("Legenda: marrom = você | água = parede | areia = caminho | círculo dourado = cristal", 12, y + 58, 12, GRAY);
    DrawText("verde = R (+energia) | vermelho = A (armadilha) | roxo = E (evento) | xadrez = S (saída)", 12, y + 70, 12, GRAY);
}

void desenhar_aviso_saida(const Jogo *jogo)
{
    if (jogo->avisoSaida <= 0) return;

    float alfa = fminf(jogo->avisoSaida / 0.5f, 1.0f);
    int faltam = jogo->MetaCristais - jogo->cristais;
    const char *linha1 = "Você ainda não possui cristais suficientes!";
    int w = MeasureText(linha1, 20) + 40, h = 66;
    int cx = GetScreenWidth() / 2;
    int x = cx - w / 2, y = (GetScreenHeight() - HUD_ALTURA) / 2 - h / 2;

    DrawRectangle(x, y, w, h, Fade((Color)
    {
        110, 20, 20, 255
    }, 0.92f * alfa));
    DrawRectangleLines(x, y, w, h, Fade(WHITE, alfa));
    texto_centro(linha1, cx, y + 12, 20, Fade(WHITE, alfa));
    texto_centro(TextFormat("Faltam %d %s para liberar a saída.", faltam, faltam == 1 ? "cristal" : "cristais"),
                 cx, y + 38, 16, Fade(LIGHTGRAY, alfa));
}

int desenhar_confirmacao(const char *titulo, const char *mensagem)
{
    const char *rotulos[2] = { "Sim", "Não" };
    int cx = GetScreenWidth() / 2, cy = GetScreenHeight() / 2;
    int botao;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));
    DrawRectangle(cx - 220, cy - 90, 440, 180, COR_FUNDO);
    DrawRectangleLines(cx - 220, cy - 90, 440, 180, GOLD);
    texto_centro(titulo, cx, cy - 72, 26, GOLD);
    texto_centro(mensagem, cx, cy - 32, 16, RAYWHITE);
    texto_centro("S = Sim     N = Não", cx, cy + 66, 14, GRAY);

    botao = desenhar_botoes(rotulos, 2, cx - 130, cy + 14, 120, 40, 20, 1);
    if (IsKeyPressed(KEY_S) || botao == 0) return 1;
    if (IsKeyPressed(KEY_N) || IsKeyPressed(KEY_ESCAPE) || botao == 1) return 0;
    return -1;
}

static void linha_estatistica(int cx, int i, const char *nome, const char *valor)
{
    DrawText(nome, cx - 180, 112 + i * 22, 18, LIGHTGRAY);
    DrawText(valor, cx + 180 - MeasureText(valor, 18), 112 + i * 22, 18, RAYWHITE);
}

int desenhar_tela_final(Tela tipo, const Jogador *jogador, const Jogo *jogo)
{
    const char *rotulos[2] = { "Jogar novamente", "Menu principal" };
    const char *titulo = "DESISTÊNCIA", *subtitulo = "Você abandonou a expedição.";
    Color cor = ORANGE;
    int cx = GetScreenWidth() / 2;
    int energia = jogador->energia > 0 ? jogador->energia : 0;
    int tempo = (int)jogador->tempo;

    if (tipo == TELA_VITORIA)
    {
        titulo = "VITÓRIA!";
        subtitulo = "Você chegou à saída com os cristais necessários!";
        cor = (Color)
        {
            90, 210, 120, 255
        };
    }
    else if (tipo == TELA_DERROTA)
    {
        titulo = "DERROTA";
        subtitulo = "Fim de jogo: sua energia chegou a 0.";
        cor = (Color)
        {
            235, 70, 70, 255
        };
    }

    texto_centro(titulo, cx, 20, 44, cor);
    texto_centro(subtitulo, cx, 72, 18, RAYWHITE);
    DrawRectangle(cx - 200, 102, 400, 192, (Color)
    {
        28, 40, 56, 255
    });
    DrawRectangleLines(cx - 200, 102, 400, 192, cor);

    linha_estatistica(cx, 0, "Cristais coletados", TextFormat("%d / %d  (meta %d)",
                      jogo->cristais, jogo->totalCristais, jogo->MetaCristais));
    linha_estatistica(cx, 1, "Energia restante", TextFormat("%d / %d", energia, jogador->energia_inicial));
    linha_estatistica(cx, 2, "Turnos jogados", TextFormat("%d", jogador->passos));
    linha_estatistica(cx, 3, "Armadilhas ativadas (A)", TextFormat("%d", jogador->armadilhas));
    linha_estatistica(cx, 4, "Eventos ativados (E)", TextFormat("%d", jogador->eventos));
    linha_estatistica(cx, 5, "Recargas coletadas (R)", TextFormat("%d", jogador->recargas));
    linha_estatistica(cx, 6, "Energia gasta / recuperada",
                      TextFormat("-%d / +%d", jogador->energia_perdida, jogador->energia_recuperada));
    linha_estatistica(cx, 7, "Tempo de jogo", TextFormat("%02d:%02d", tempo / 60, tempo % 60));

    texto_centro("R jogar novamente   |   Q sair   |   A/D + ENTER: escolher", cx, 354, 14, GRAY);
    int botao = desenhar_botoes(rotulos, 2, cx - 200, 308, 190, 40, 20, 1);
    if (IsKeyPressed(KEY_R)) return 0;
    if (IsKeyPressed(KEY_Q)) return 2;
    return botao;
}
