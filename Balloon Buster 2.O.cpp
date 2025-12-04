#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

int playerPos;
int balloonX, balloonY;
int bulletX = -1, bulletY = -1;
int score;
int lives;

void clear_screen_fast() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0,0};
    SetConsoleCursorPosition(h,pos);
}

void resetBalloon() {
    balloonX = rand() % WIDTH;
    balloonY = 0;
}

void draw() {
    clear_screen_fast();

    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            if(i==balloonY && j==balloonX) printf("O");
            else if(i==bulletY && j==bulletX) printf("|");
            else if(i==HEIGHT-1 && j==playerPos) printf("A");
            else printf(" ");
        }
        printf("\n");
    }
    printf("Score: %d  Lives: %d\n", score, lives);
    printf("Controls: LEFT/RIGHT arrows or A/D to move, SPACE to shoot\n");
}

void input() {
    if(_kbhit()) {
        char ch = getch();

        // ------------ HANDLE ARROW KEYS ------------
        if(ch == 0 || ch == -32) {
            ch = getch();
            if(ch == 75 && playerPos>0) playerPos--;           // LEFT arrow
            else if(ch == 77 && playerPos<WIDTH-1) playerPos++; // RIGHT arrow
            else if(ch == 72 && balloonY > 0) balloonY--;       // UP arrow
            else if(ch == 80 && balloonY < HEIGHT-2) balloonY++; // DOWN arrow
        }

        // ------------ HANDLE WASD KEYS ------------
        else {
            if(ch == 'a' && balloonX > 0) balloonX--;          // left
            if(ch == 'd' && balloonX < WIDTH-1) balloonX++;    // right
            if(ch == 'w' && balloonY > 0) balloonY--;          // up
            if(ch == 's' && balloonY < HEIGHT-2) balloonY++;   // down

            if(ch == ' ' && bulletY == -1) {  // shoot bullet
                bulletX = playerPos;
                bulletY = HEIGHT-2;
            }
        }
    }
}

void logic() {
    if(bulletY != -1) bulletY--;

    if(bulletX == balloonX && bulletY == balloonY) {
        score++;
        bulletY = -1;
        resetBalloon();
    }

    static int counter = 0;
    counter++;
    if(counter >= 3) {
        balloonY++;
        counter = 0;
    }

    if(balloonY >= HEIGHT-1) {
        lives--;
        resetBalloon();
    }

    if(bulletY < 0) bulletY = -1;
}

int main() {
    srand(time(0));
    playerPos = WIDTH/2;
    score = 0;
    lives = 3;
    resetBalloon();

    printf("?? Welcome to Balloon Shooter! ??\n");
    printf("Use A/D or ? ? to move.\n");
    printf("Use W/S or ? ? to adjust balloon.\n");
    printf("Press SPACE to shoot.\n");
    printf("Press any key to start...\n");
    getch();

    while(lives > 0) {
        draw();
        input();
        logic();
        Sleep(150);
    }

    clear_screen_fast();
    printf("?? GAME OVER ??\n");
    printf("Your final score: %d\n", score);

    return 0;
}
