#ifndef TrabalhoFinal_H
#define TrabalhoFinal_H

//--------------------------------------------
// CONSTANTES
#include <stdio.h>
#include <string.h>
#include "raylib.h"

//CONSTANTES PARA JOGADOR
#define MAXNOMEJOGADOR 10
#define MAXNOMEARQUIVO 10
#define MAXJOGADORES 10

//OUTRAS
#define OPCOES 4
#define LARGURA 960
#define ALTURA 800

//CONSTANTES PARA AVIÃO
#define LARGURA_AVIAO 40
#define ALTURA_AVIAO 40

//CONSTANTES PARA TIROS
#define LARG_TIRO 5
#define COMPR_TIRO 10
#define MAXTIROS 45
#define VEL_TIRO -8

//--------------------------------------------
// ESTRUTURAS

typedef struct{
    char nomeJogador[MAXNOMEJOGADOR];
    int idJogador;
    int pontuacao;
}JOGADOR;

typedef struct{
    JOGADOR rankingJogadores[MAXJOGADORES];
}RANKING;


//--------------------------------------------
// PROTÓTIPOS:

int menu();

void novoJogo();

void salvaJogo();

JOGADOR criaJogador();

void carregarJogo();

void imprimeRanking(RANKING r);

JOGADOR criaJogador(char nomearquivo[]){
    JOGADOR j_return, j_aux;
    FILE *arq;
    long int tamanho;

    if((arq = fopen(nomearquivo, "ab+")) == NULL)
        printf("Erro ao tentar abrir arquivo.\n");
    else{
        printf("Informe seu nome: ");
        fgets(j_return.nomeJogador, MAXNOMEJOGADOR + 2, stdin);
        j_return.nomeJogador[strlen(j_return.nomeJogador) - 1] = '\0';

        fseek(arq, 0, SEEK_END);
        tamanho = ftell(arq);

        if(tamanho == 0)
            j_return.idJogador = 1;
        else{
            //aponta para o último jogador salvo
            fseek(arq, -sizeof(JOGADOR), SEEK_END);

            //atribui o inteiro seguinte ao id de j_return
            if(fread(&j_aux, sizeof(JOGADOR), 1, arq) == 1)
                j_return.idJogador = j_aux.idJogador + 1;
            else{
                printf("Erro ao ler ultimo registro.\n");
                j_return.idJogador = -1;
            }
        }
    }
    fclose(arq);
    j_return.pontuacao = 0;

return j_return;
}

int menu(){

int estado = 0;
    int opcaoSelecionada = 0, posicaoY;
    char nomeJogo[50] = "RIVER INF";
    char inicioJogo[150] = "Pressione Enter para iniciar";
    char novoJogo[50] = "Novo jogo";
    char carregaJogo[50] = "Carregar jogo";
    char rankingJogo[50] = "Ranking";
    char sairJogo[50] = "Sair";

        InitWindow(LARGURA, ALTURA, "River INF");
        SetTargetFPS(60);


            while (estado == 0){
                // fazer uma confirmacao com esc depois !
                BeginDrawing();
                ClearBackground(DARKBLUE);
                DrawText(nomeJogo, 60, 300, 60, YELLOW);
                DrawText(inicioJogo, 15, 420, 30, YELLOW);

                // Opcoes:
                DrawText(novoJogo, 650, 200, 40, YELLOW);
                DrawText(carregaJogo, 650, 300, 40, YELLOW);
                DrawText(rankingJogo, 650, 400, 40, YELLOW);
                DrawText(sairJogo, 650, 500, 40, YELLOW);

                //  Onde esta o "quadradinho" de selecao
                posicaoY = 210 + opcaoSelecionada * 100;            // opcaoSelecionada eh a posicao de cada opcao no eixo Y (200, 300, 400...)
                DrawRectangle(610, posicaoY, 20, 20, YELLOW);

                EndDrawing();
                //se clicar seta para baixo ou "s"
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)){
                    opcaoSelecionada++;
                    //desloca o botão para o início caso ele ultrapasse a parte inferior da tela
                    if (opcaoSelecionada >= OPCOES)
                        opcaoSelecionada = 0;
                }else
                    //se clicar seta para cima ou "w"
                    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)){
                        opcaoSelecionada--;
                        //desloca o botão para o fim caso ele ultrapasse a parte superior da tela
                        if (opcaoSelecionada < 0)
                            opcaoSelecionada = OPCOES - 1;
                    }else
                        if (IsKeyPressed(KEY_ENTER)){

                            switch(opcaoSelecionada){
                                case 0:
                                    // novo jogo
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(novoJogo, 650, 200, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 1:
                                    // carregar jogo
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(carregaJogo, 650, 300, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 2:
                                    // ranking
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(rankingJogo, 650, 400, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 3:
                                    // sair
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(sairJogo, 650, 500, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                            }
                        }
                    }

return opcaoSelecionada;
}

#endif
