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
    TIRO tiros [MAXTIROS];

    strcpy(jogador.nomeJogador, "Jessica");
    jogador.idJogador = 1;
    jogador.pontuacao = 0;

    int n = 0, h = 0, p = 0;
    int faseAtual = 1;
    bool morreu = false;

    char *telasFase1[] = {"fase1_pt1.txt", "fase1_pt2.txt"};
    int numTelasFase1 = 2;
    int atualTelaFase1 = 0;
    float tempo_colisao;
    char mapa[TAM_LINHA][TAM_COL];
    Texture2D atualizaPosicao_aviao = aviao.centralizado;

    Rectangle aviao_colisao = {aviao.posicao.x, aviao.posicao.y, LARGURA_SPRITE, ALTURA_SPRITE};
    Vector2 saidaTiro;
    escolha = menu();
    aviao = CriaAviao();
    carregarFase(telasFase1[atualTelaFase1], mapa);
    carregarInimigos(mapa, navio, helic, &n, &h);

    int linhaCamera = encontraLinhaCamera(mapa);

    Camera2D camera = {0};
    camera.target.x = aviao.posicao.x + LARGURA_SPRITE/2;
    camera.target.y = linhaCamera*TAM + ALTURA_MAPA/2;
    camera.offset = (Vector2){LARGURA_MAPA/2, ALTURA_MAPA/2};
    camera.rotation = 0;
    camera.zoom = 1.0f;

    aviao.posicao.y = camera.target.y + ALTURA_MAPA/2 - ALTURA_SPRITE/2;

    for (int i=0; i < MAXTIROS; i++)
        tiros[i].ativo = false;

    while (!WindowShouldClose())                // loop principal do jogo
    {

        camera.target.y -= VEL_SCROLL;
        aviao.posicao.y = camera.target.y + ALTURA_MAPA/2 - ALTURA_SPRITE;

                if(camera.target.y < -400)
                {
                   if (faseAtual == 1)
                   {
                       atualTelaFase1++;

                       if (atualTelaFase1 < numTelasFase1)
                       {
                           resetaInimigos(navio, helic, &n, &h);
                           carregarFase(telasFase1[atualTelaFase1], mapa);
                           carregarInimigos(mapa, navio, helic, &n, &h);
                           camera.target.y = linhaCamera * TAM + ALTURA_MAPA/2;
                           aviao.posicao.y = camera.target.y - ALTURA_MAPA/2 + ALTURA_SPRITE/2;

                           aviao.combustivel -=10;
                       } else
                       {
                           faseAtual = 2;
                           atualTelaFase1 = 0;
                           resetaInimigos(navio, helic, &n, &h);
                           carregarFase("fase2.txt", mapa);
                           carregarInimigos(mapa, navio, helic, &n, &h);

                           linhaCamera = encontraLinhaCamera(mapa);
                           camera.target.y = linhaCamera * TAM + ALTURA_MAPA/2;
                           aviao.posicao.y = camera.target.y - ALTURA_MAPA/2 + ALTURA_SPRITE/2;

                           aviao.combustivel -=10;
                       }
                   } else if (faseAtual == 2)
                   {
                       faseAtual++;
                       resetaInimigos(navio, helic, &n, &h);
                       carregarFase("fase3.txt", mapa);
                       carregarInimigos(mapa, navio, helic, &n, &h);
                   }
                }


            BeginDrawing();
            ClearBackground(DARKBLUE);

            BeginMode2D(camera);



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

            ColisaoTerraAviao(&aviao, aviao_colisao, mapa, &atualizaPosicao_aviao, &morreu, &tempo_colisao);
            ColisaoInimigosAviao(&aviao, aviao_colisao, navio, helic, n, h, &atualizaPosicao_aviao, &morreu, &tempo_colisao);
            resetaAviao(&aviao, &atualizaPosicao_aviao, &morreu, &tempo_colisao);


            for(int i=0; i<n; i++)
                if(navio[i].ativo)
                    atualizaPosicaoInimigos(mapa, &navio[i]);

            for(int i=0; i<h; i++)
                if(helic[i].ativo)
                    atualizaPosicaoInimigos(mapa, &helic[i]);


            DrawTexture(atualizaPosicao_aviao, aviao.posicao.x, aviao.posicao.y, WHITE);

            for (int i=0; i < MAXTIROS; i++)
                DesenhaTiro(tiros[i]);


            EndMode2D();


            /* ISSO AQUI PRECISA IR PARA UMA FUNÇÃO DEPOIS
            ============================================= */
                char textoCabecalho[200];

                DrawRectangle(5, 5, LARGURA_MAPA-20, 25, DARKGRAY);
                sprintf(textoCabecalho, "Vidas: %d\t\t Combustivel: %d\t\t Nivel: %d\t\t Score: %d\t\t", aviao.vidas, aviao.combustivel, faseAtual, jogador.pontuacao);
                DrawText(textoCabecalho, 10, 10, 20, WHITE);
            //===============================================


            EndDrawing();


    }

    UnloadTexture(aviao.centralizado);
    CloseWindow();

return 0;
}
