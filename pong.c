#include <SDL2/SDL_events.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_shape.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define L 1200
#define A 720


int main(int args, char **argc){
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *tela = SDL_CreateWindow("Pong Game",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, L, A,0);
  SDL_Surface *s = SDL_GetWindowSurface(tela);
  SDL_Event evento;
  bool rodando = true;
  srand(time(NULL));
  int valorAleatorio = rand()%2;
  
  float qtPontosP1 = 0;
  float qtPontosP2 = 0;
  //Declaração do retangulo dos players, bola e suas respectivas velocidades.
  SDL_Rect player1 = (SDL_Rect){1100, 360-180, 25, 180};
  SDL_Rect player2 = (SDL_Rect){100,360-180,25,180};
  SDL_Rect bola = (SDL_Rect){600-50,360-50, 50,50};
  float velocidadeP1 = 15.0;
  float velocidadeP2 = 15.0;
  float velocidadeBola = 10;

  while(rodando){
    //Movimentação da bola, é escolhido um numero aleatório entre 0 e 1. Caso seja 1, a bola vai pra direita, caso 0, esquerda.
    
    if(valorAleatorio == 0){
      bola.x +=velocidadeBola;
    }
    if(valorAleatorio == 1) {
      bola.x -=velocidadeBola;
    } 
    //Aqui sera feita as entradas do teclado.
    while(SDL_PollEvent(&evento)){
      if(evento.type == SDL_QUIT){
        rodando = false;
      }
      if(evento.type == SDL_KEYDOWN ){
        //Depois tentar implementar uma movimentação mais suave pros blocos
        switch (evento.key.keysym.sym) {
          case SDLK_w:
              player2.y -= velocidadeP2;
              break;
              
          case SDLK_s:
            player2.y += velocidadeP2;
            break;
      }
    }
    }

    //Verificação de colisão na vertical player1
    if(player1.y < 0){
      player1.y = 0;
    }    
    if(player1.y > A-180){
      player1.y = A-180;
    }
    
    //Verificação de colisão na vertical player2.
    if(player2.y < 0){
      player2.y = 0;
    }
    if(player2.y > A-180){      
        player2.y = A-180;
    }

    //Verificação de colisão da bola com as paredes verticais
    if(bola.x > L-bola.w){
       //Player 2 pontuou
       qtPontosP2 ++;
       bola.x = 600-50;
       bola.y = 360-50;
       valorAleatorio = rand()%2;
    }

    if(bola.x < 0){
      //Player 1 pontuou
      qtPontosP1 ++;
      bola.x = 600-50;
      bola.y = 360-50;
      valorAleatorio = rand()%2;
      
    }

    //Verificação de colisão da bola com o player 1
    int i = i;
    //Verificação de colisão da bola com o player 2
    if(bola.x <= player2.y-25){
      bola.x += velocidadeBola;
      bola.y -= velocidadeBola-3;
      printf("entrei aqui %d", i);
      i++;
    }

    //Colisão da bola com as paredes verticais
    if(bola.y <= 0){
      bola.y += velocidadeBola;
      bola.x += velocidadeBola;
      printf("Posicao bola: %d \n", bola.y);
     }
    if(bola.y > A-bola.h){
         //Se encontrou um limite, inverte o sinal/sentido da velocidade
      bola.y += velocidadeBola;
     }
       
    //Após a declaração, aqui colocamos o preenchimento de cada retangulo.
    SDL_FillRect(s, NULL, 0x000000);
    SDL_FillRect(s, &player1, 0xffffff); //Player 1
    SDL_FillRect(s, &player2, 0xffffff); //Player 2
    SDL_FillRect(s, &bola,0xffffff); //Bola
    
    //Aqui fica a parte de atulização da tela
    SDL_UpdateWindowSurface(tela);
    SDL_Delay(20);
  }
  return 0;
}
