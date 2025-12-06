#include "raylib.h"
#include "Trabalho Final.h"
#include <stdio.h>
#include <string.h>


// Menu do jogo, depois vira uma funcao!

int main (void){

    InitWindow(LARGURA_MAPA, ALTURA_MAPA, "RIVER INF");             // inicializa a janela do jogo, de nome "RIVER INF"
    SetTargetFPS(60);

    int escolha;
    AVIAO aviao;
    INIMIGO navio[10], helic[MAXINIM], ponte[MAXINIM];
    int n = 0, h = 0, p = 0;

    int morreu = 0;
    float tempo_colisao;
    Texture2D atualizaPosicao_aviao = aviao.centralizado, navioa;
    char mapa[TAM_LINHA][TAM_COL], mapaElemento;
    Rectangle aviao_colisao = {aviao.posicao.x, aviao.posicao.y, LARGURA_SPRITE, ALTURA_SPRITE};
    char nomearquivo[MAXNOMEARQUIVO] = "Teste";

    escolha = menu();
    aviao = CriaAviao();

    while (!WindowShouldClose())                // loop principal do jogo
    {

            BeginDrawing();
            ClearBackground(DARKBLUE);
            carregarFase(1, mapa);

            //MOVE AVIÃO
            if (!morreu)
            {
                aviao.posicao.y += VEL_AVIAO;               // -= para o aviao ir para cima

                    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))                // se o jogador clicar na seta para esquerda ou em 'a', o avião vira para a esquerda
                    {
                        atualizaPosicao_aviao = aviao.curvaEsquerda;
                        aviao.posicao.x -= 5;                                                                      // e se movimenta pelo eixo x

                    } else
                        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))           // se o jogador clicar na seta para direita ou em 'd', o avião vira para a direita
                        {
                            atualizaPosicao_aviao = aviao.curvaDireita;
                            aviao.posicao.x += 5;                                                                      // e se movimenta pelo eixo x

                        } else                                              // senão, não vira para nenhum dos lados
                            atualizaPosicao_aviao = aviao.centralizado;
            }


            aviao_colisao.x = aviao.posicao.x;                 // assim o retângulo (para lógica de colisão) acompanha o movimento do avião
            aviao_colisao.y = aviao.posicao.y;

            for (int i = 0; i < TAM_LINHA; i++)         // para desenhar o mapa
            {
                for (int j = 0; j < TAM_COL; j++)
                {       printf("%c", mapa[i][j] == '\0' ? '0' : mapa[i][j]);
                        mapaElemento = mapa[i][j];
                        Rectangle colisao = {j*TAM, i*TAM, TAM, TAM};

                        switch (mapaElemento)                   // o switch case substitui os caracteres pelos retângulos
                        {
                            case 'T':
                                DrawRectangle(j*TAM, i*TAM, TAM, TAM, DARKGREEN);

                                if (!morreu && CheckCollisionRecs(aviao_colisao, colisao))        // "morreu" eh uma flag, se ela nao for falsa e houver colisão:
                                {
                                    atualizaPosicao_aviao = aviao.explosao;                                                         // muda o sprite de avião para explosão
                                    morreu = 1;                                                                                 // muda o valor dela para 1
                                    tempo_colisao = GetTime();                                                      // função que retorna quantos segundos se passaram desde
                                }                                                                                                  // que o jogo começou a ser executado
                                                                                                                                                    // utilizada aqui para que a animação de colisão seja vista
                                break;

                            case 'N':
                                break;
                        }
                }
            }

            if (morreu)     // se "morreu" for verdadeira (1):
            {
                if (GetTime() - tempo_colisao > 0.5)    // o "tempo_colisao" está "travado" no tempo em que ocorreu a colisão, enquanto o GetTime() aumenta pois
                {                                                          // o jogo ainda está rodando, e se essa subtração for maior que 0.5 (o que vai ocorrer), reseta a posição do avião
                    aviao.posicao.x = (LARGURA_MAPA/2) - (LARGURA_SPRITE/2);
                    aviao.posicao.y = ALTURA_MAPA - ALTURA_SPRITE - 150;
                    atualizaPosicao_aviao = aviao.centralizado;
                    morreu = 0;                                         // e o "morreu" volta a ser falso (0)
                }
            }

            //DrawTexture(navio, navioPosX, navioPosY, WHITE);
            DrawTexture(atualizaPosicao_aviao, aviao.posicao.x, aviao.posicao.y, WHITE);
            EndDrawing();
    }

    UnloadTexture(aviao.centralizado);
    CloseWindow();

return 0;
}
