#include "raylib.h"             // inclusão da biblioteca Raylib
#include "Trabalho Final.h"     // header contendo nossas funções
#include <stdio.h>
#include <string.h>

int main (void){

        /*=====================================
            VARIÁVEIS E INICIALIZAÇÕES
        ======================================*/

    InitWindow(LARGURA_MAPA, ALTURA_MAPA, "RIVER INF");             // inicializa a janela do jogo, de nome "RIVER INF"
    SetTargetFPS(60);                                               // e definimos 60 FPS

    int escolha;     // variável que controla a escolha do menu

    AVIAO aviao;                                // aviao, do tipo AVIAO (estrutura)
    INIMIGO navio[MAXINIM], helic[MAXINIM];      // navios e helicópteros (no máximo 10 por fase), do tipo INIMIGO (estrutura)
    PONTE pontes[MAXINIM];                      // pontes (no máximo 10 por fase), do tipo PONTE (estrutura)
    JOGADOR jogador;                            // jogador do tipo JOGADOR (estrutura)
    TIRO tiros [MAXTIROS];                      // e tiros do tipo TIRO (estrutura) com no máximo 50 tiros no total

    jogador.pontuacao = 0;                      // contador da pontuação do jogador

    int n = 0, h = 0, p = 0;                    // contador de inimigos e ponte
    int faseAtual = 1;                          // fase atual é 1, primeira fase
    bool morreu = false;                        // variável booleana "morreu" para verificar se o avião morreu após uma colisão
    float tempo_colisao;                        // tempo_colisao é um float que recebe um valor da função GetTime() para "atrasar" o respawn do avião, aparecendo a animação de explosão
    char mapa[TAM_LINHA][TAM_COL];              // matriz para o mapa
    Texture2D atualizaPosicao_aviao = aviao.centralizado;       // textura do avião, está sendo atualizada conforme a função moveAviao(), mas inicia centralizada
    Texture2D gasolina = LoadTexture("Imagens\\gasolina.png");  // textura do posto de gasolina

    Rectangle aviao_colisao = {aviao.posicao.x, aviao.posicao.y, LARGURA_SPRITE, ALTURA_SPRITE};    // retângulo para o avião, auxilia na verificação de colisões
    Vector2 saidaTiro;          // Vector2 (x, y) verifica se saiu um tiro do avião
    escolha = menu();           // menu do jogo
    aviao = CriaAviao();        // CriaAviao() cria um novo aviao e atribui à variável aviao do tipo AVIAO
    carregarFase(faseAtual, mapa);      // carregarFase() recebe a faseAtual (no momento, 1) e um mapa
    carregarInimigos(mapa, navio, helic, &n, &h);       //carregarInimigos() recebe um mapa, os inimigos contidos nele e a quantidade deles

    int linhaCamera = encontraLinhaCamera(mapa);        // função que encontra a linha na qual a câmera deve iniciar, corrigindo o problema onde ela iniciava em um lugar indevido

    Camera2D camera = {0};      // variável camera do tipo Camera2D
    camera.target.x = aviao.posicao.x + LARGURA_SPRITE/2;       // alvo da câmera no eixo x
    camera.target.y = linhaCamera*TAM + ALTURA_MAPA/2;          // alvo da câmera no eixo y
    camera.offset = (Vector2){LARGURA_MAPA/2, ALTURA_MAPA/2};   // demais configurações para a câmera
    camera.rotation = 0;
    camera.zoom = 1.0f;

    aviao.posicao.y = camera.target.y + ALTURA_MAPA/2 - ALTURA_SPRITE/2;    // posição y do avião recebe o alvo da câmera em y

    for (int i=0; i < MAXTIROS; i++)    // inicializa todos os tiros como "false", estão inativos
        tiros[i].ativo = false;



    /*=====================================
            LOOP PRINCIPAL DO JOGO
    ======================================*/


    while (!WindowShouldClose())
    {
        camera.target.y -= VEL_SCROLL;          // velocidade do scroll da câmera
        aviao.posicao.y = camera.target.y + ALTURA_MAPA/2 - ALTURA_SPRITE-100;   // altura do avião no início do mapa

            if(camera.target.y  < -400)         // -400 foi o valor que encontramos para que a fase não seja alterada no meio de outra
            {
                faseAtual++;            // troca de fase

                if (faseAtual > 5) // volta para o menu se as fases acabarem
                {
                    escolha = menu();
                    faseAtual = 1;
                }

                zeraInimigos(navio, helic, &n, &h);   // e reseta os inimigos da próxima fase

                carregarFase(faseAtual, mapa);          // carrega a nova fase
                carregarInimigos(mapa, navio, helic, &n, &h);   // e carrega os inimigos novos com base no novo mapa

                linhaCamera = encontraLinhaCamera(mapa);        // encontra a linha da câmera para ajustá-la
                camera.target.y = linhaCamera * TAM + ALTURA_MAPA/2;    // e reinicia as configurações tanto de câmera
                aviao.posicao.y = camera.target.y - ALTURA_MAPA/2 + ALTURA_SPRITE/2;    // quanto de avião

                aviao.combustivel -= 10;    // e perde 10 de combustível a cada troca de tela
            }


            BeginDrawing();             // começa a desenhar
            ClearBackground(DARKBLUE);  // DARKBLUE, espaços vazios
            desenhaMapa(mapa);

            BeginMode2D(camera);        // inicia a câmera



            // Atirar

            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_K))
            {
                saidaTiro.x = aviao.posicao.x + LARGURA_SPRITE/2 -2;
                saidaTiro.y = aviao.posicao.y;
                DispararTiro(tiros, saidaTiro);
            }


            for (int i=0; i < MAXTIROS; i++)
                AtualizarTiro(&jogador, navio, helic, pontes, &n, &h, &p, &tiros[i], camera);


            moveAviao(&aviao, &atualizaPosicao_aviao, &morreu); // função que movimenta o avião
            aviao_colisao.x = aviao.posicao.x;                 // assim o retângulo (para lógica de colisão)
            aviao_colisao.y = aviao.posicao.y;                 // acompanha o movimento do avião


            desenhaIlha(mapa);      // desenha o mapa
            postoGasolina(mapa, gasolina, &aviao, &morreu);   // lógica do posto de gasolina

            ColisaoTerraAviao(&aviao, aviao_colisao, mapa, &atualizaPosicao_aviao, &morreu, &tempo_colisao);        // funções de colisão
            ColisaoIlhaAviao(&aviao, aviao_colisao, mapa, &atualizaPosicao_aviao, &morreu, &tempo_colisao);
            ColisaoInimigosAviao(&aviao, aviao_colisao, navio, helic, n, h, &atualizaPosicao_aviao, &morreu, &tempo_colisao);
            resetaAviao(&aviao, &atualizaPosicao_aviao, &morreu, &tempo_colisao);

                if (aviao.vidas <= 0)
                {
                    escolha = menu();
                    aviao.vidas = 3;
                }


            for(int i=0; i<n; i++)      // carrega os inimigos no mapa
                if(navio[i].ativo)
                    atualizaPosicaoInimigos(mapa, &navio[i]);

            for(int i=0; i<h; i++)
                if(helic[i].ativo)
                    atualizaPosicaoInimigos(mapa, &helic[i]);


            DrawTexture(atualizaPosicao_aviao, aviao.posicao.x, aviao.posicao.y, WHITE);        // desenha o avião

            for (int i=0; i < MAXTIROS; i++)        // desenha os tiros
                DesenhaTiro(tiros[i]);


            EndMode2D();    // encerra a câmera


            /* CONTADOR DE PONTUAÇÃO, VIDAS E NÍVEIS
            ============================================= */
                char textoCabecalho[200];

                DrawRectangle(5, 100, LARGURA_MAPA-20, 25, DARKGRAY);
                // esse sprintf guarda a string em um buffer, e depois colocamos ela no DrawText
                sprintf(textoCabecalho, "Vidas: %d\t\t Combustivel: %d\t\t Nivel: %d\t\t Score: %d\t\t", aviao.vidas, aviao.combustivel, faseAtual, jogador.pontuacao);
                DrawText(textoCabecalho, 10, 100, 20, WHITE);
            //=============================================

                if (escolha == 3)
                    CloseWindow();


            EndDrawing();   // encerra o desenho

    }

    UnloadTexture(aviao.centralizado);  // descarrega a textura avião
    CloseWindow();  // fecha a janela

return 0;   // fim do jogo
}
