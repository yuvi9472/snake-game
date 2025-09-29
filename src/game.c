#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "linuxconio.h"
#include <unistd.h>

#define HEIGHT 20
#define WIDTH 40

int snakeTailX[100], snakeTailY[100];

int snakeTailLen;
int gameover, key, score;
int x, y, fruitx, fruity;

void setup(){
    gameover = 0;
    key = 2;

    x = WIDTH / 2;
    y = HEIGHT / 2;

    fruitx = rand() % WIDTH;
    fruity = rand() % HEIGHT;

    while(fruitx == 0){
        fruitx = rand() % WIDTH;
    }
    while(fruity == 0){
        fruity = rand() % HEIGHT;
    }

    score = 0;
    snakeTailLen = 0;
}

void draw() {
    system("clear");

    for (int i = 0; i < WIDTH; i++)
        printf("=");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        printf("#");

        for (int j = 1; j < WIDTH - 1; j++) {
            if (i == y && j == x) {
                printf("O");
            } else if (i == fruity && j == fruitx) {
                printf("*");
            } else {
                int printedTail = 0;
                for (int k = 0; k < snakeTailLen; k++) {
                    if (snakeTailX[k] == j && snakeTailY[k] == i) {
                        printf("o");
                        printedTail = 1;
                        break;
                    }
                }
                if (!printedTail) printf(" ");
            }
        }

        printf("#\n");
    }

    for (int i = 0; i < WIDTH; i++)
        printf("=");
    printf("\n");

    printf("score = %d\n", score);
    printf("Press W, A, S, D for movement.\n");
    printf("Press X to quit.\n");
}


void input(){
    if(kbhit()){
        switch(tolower(getch())){
            case 'a':
                if(key != 1)
                    key = 1;
                break;
            case 'd':
                if(key != 2)
                    key = 2;
                break;
            case 'w':
                if(key != 3)
                    key = 3;
                break;
            case 's':
                if(key != 4)
                    key = 4;
                break;
            case 'x':
                gameover = 1;
                break;
        }
    }
}

void logic(){
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    snakeTailX[0] = x;
    snakeTailY[0] = y;

    int prev2X, prev2Y;
    for(int k = 1; k < snakeTailLen; k++){
        prev2X = snakeTailX[k];
        prev2Y = snakeTailY[k];
        snakeTailX[k] = prevX;
        snakeTailY[k] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    
    switch (key)
    {
    case 1:
        x--;
        break;
    case 2:
        x++;
        break;
    case 3:
        y--;
        break;
    case 4:
        y++;
        break;
    default:
        break;
    }
    
    if (x == 0 || x >= WIDTH-1 || y < 0 || y >= HEIGHT){
        gameover = 1;
    }

    for (int i = 0; i < snakeTailLen; i++){
        if (x == snakeTailX[i] && y == snakeTailY[i]){
            gameover = 1;
        }
        
    }

    if (x == fruitx && y == fruity){
        fruitx = rand() % WIDTH;
        fruity = rand() % HEIGHT;
        while (fruitx == 0){
            fruitx = rand() % WIDTH;
        }
        while (fruity == 0){
            fruity = rand() % HEIGHT;
        }
        
        score += 1;
        snakeTailLen++;
    }
    
}

void main(){
    setup();

    while (!gameover){
        
        draw();
        input();
        logic();
        usleep(100000);

    }
    
}