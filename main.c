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
    INIMIGO navio[MAXINIM], helic[MAXINIM];
    PONTE pontes[MAXINIM];
    JOGADOR jogador;

    strcpy(jogador.nomeJogador, "Jessica");
    jogador.idJogador = 1;
    jogador.pontuacao = 0;


    TIRO tiros [MAXTIROS];
    int n = 0, h = 0, p = 0;
    int morreu = 0;
    float tempo_colisao;
    Texture2D atualizaPosicao_aviao = aviao.centralizado;
    char mapa[TAM_LINHA][TAM_COL];
    Rectangle aviao_colisao = {aviao.posicao.x, aviao.posicao.y, LARGURA_SPRITE, ALTURA_SPRITE};
    Vector2 saidaTiro;
    escolha = menu();
    aviao = CriaAviao();
    carregarFase(1, mapa);
    carregarInimigos(mapa, navio, helic, &n, &h);



    for (int i=0; i < MAXTIROS; i++)
        tiros[i].ativo = false;

    while (!WindowShouldClose())                // loop principal do jogo
    {

            BeginDrawing();
            ClearBackground(DARKBLUE);

            // Atirar

            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_K))
            {
                saidaTiro.x = aviao.posicao.x + LARGURA_SPRITE/2 -2;
                saidaTiro.y = aviao.posicao.y;
                DispararTiro(tiros, saidaTiro);
            }


            for (int i=0; i < MAXTIROS; i++)
                AtualizarTiro(&jogador, navio, helic, pontes, &n, &h, &p, &tiros[i]);


            moveAviao(&aviao, &atualizaPosicao_aviao, &morreu);
            aviao_colisao.x = aviao.posicao.x;                 // assim o retângulo (para lógica de colisão) acompanha o movimento do avião
            aviao_colisao.y = aviao.posicao.y;

            desenhaMapa(mapa);

            if (morreu)
            {

                if (GetTime() - tempo_colisao < 0.5)     // se "morreu" for verdadeira (1):
                {
                    atualizaPosicao_aviao = aviao.explosao;
                        // o "tempo_colisao" está "travado" no tempo em que ocorreu a colisão, enquanto o GetTime() aumenta pois
                 }
                 else
                 {                                                              // o jogo ainda está rodando, e se essa subtração for maior que 0.5 (o que vai ocorrer), reseta a posição do avião
                    aviao.posicao.x = (LARGURA_MAPA/2) - (LARGURA_SPRITE/2);
                    aviao.posicao.y = ALTURA_MAPA - ALTURA_SPRITE - 150;
                    atualizaPosicao_aviao = aviao.centralizado;
                    morreu = 0;                                         // e o "morreu" volta a ser falso (0)
                 }
            }


            for(int i=0; i<n; i++)
                if(navio[i].ativo)
                    atualizaPosicaoInimigos(mapa, &navio[i]);

            for(int i=0; i<h; i++)
                if(helic[i].ativo)
                    atualizaPosicaoInimigos(mapa, &helic[i]);


            DrawTexture(atualizaPosicao_aviao, aviao.posicao.x, aviao.posicao.y, WHITE);

            for (int i=0; i < MAXTIROS; i++)
                DesenhaTiro(tiros[i]);

            EndDrawing();

    }

    UnloadTexture(aviao.centralizado);
    CloseWindow();

return 0;
}
