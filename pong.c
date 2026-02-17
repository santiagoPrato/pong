#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>


#define WIDTH 80
#define HEIGHT 24 

void border(char screen[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {        
        for (int j = 0; j < WIDTH; j++) {     
            if (i == 0 || i == HEIGHT - 1) {
                screen[i][j] = '=';
            }
            else if (j == 0 || j == WIDTH - 1) {
                screen[i][j] = '|';
            }
            else {
                screen[i][j] = ' ';
            }
        }
    }
}


void raquetPlayer(char screen[HEIGHT][WIDTH], int iniplayer, int endplayer){
    for(int i = iniplayer; i < endplayer; i++){
        for(int j = 2; j <= 3; j++){
            screen[i][j] = 'X';
        }
    }
}

void raquetIa(char screen[HEIGHT][WIDTH], int iniia, int endia){
    for(int i = iniia; i < endia; i++){
        for(int j = WIDTH - 4; j <= WIDTH - 3; j++){
            screen[i][j] = 'X';
        }
    }
}

void ball(char screen[HEIGHT][WIDTH], int ball_x, int ball_y){
    screen[ball_y][ball_x] = 'O';
}

void printScreen(char screen[HEIGHT][WIDTH]){
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            if(screen[i][j] == 'O'){
                printf("\033[31m%c\033[0m", screen[i][j]);
            } else {
                printf("%c", screen[i][j]);
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

char getch_nb(void) {
    char c = getchar();
    return c;
}

void draw(char screen[HEIGHT][WIDTH]){
    system("clear");
    printScreen(screen);
}

void input(int *iniplayer, int *endplayer, int *iniia, int *endia, int *ball_x, int *ball_y, int *mod_ball_x, int *mod_ball_y, int *mod_ia, int *score){
    char key;

    if(*ball_y == 1 || *ball_y == HEIGHT -2){
        *mod_ball_y *= -1;
    }

    if(*ball_x == 1 || *ball_x == WIDTH - 2){
        *score = 1;
    }

    if(*ball_x == 4){
        for(int i = (*iniplayer); i <= (*endplayer); i++){
            if(i == (*ball_y)){
                *mod_ball_x *= -1;
            }
        }
    }

    if(*ball_x == WIDTH - 5){
        for(int i = (*iniia); i<= (*endia); i++){
            if(i == (*ball_y)){
                *mod_ball_x *= -1;
            }
        }
    }

    if(*iniia == 1 || *endia == HEIGHT - 1){
        *mod_ia *= -1;
    }

    if(*score == 0){
        *ball_x += *mod_ball_x;
        *ball_y += *mod_ball_y;

        *iniia += *mod_ia;
        *endia += *mod_ia;

        if (kbhit()) {
            char key = getch_nb();

            if (key == 'w' && *iniplayer > 1) {
                (*iniplayer)--;
                (*endplayer)--;
            }

            if (key == 's' && *endplayer < HEIGHT - 2) {
                (*iniplayer)++;
                (*endplayer)++;
            }
        }
    }

}

void update(char screen[HEIGHT][WIDTH], int iniplayer, int endplayer, int iniia, int endia, int ball_x, int ball_y){
    border(screen);
    raquetPlayer(screen, iniplayer, endplayer);
    raquetIa(screen, iniia, endia);
    ball(screen, ball_x, ball_y);
}

void gameLoop(char screen[HEIGHT][WIDTH], int iniplayer, int endplayer, int iniia, int endia, int ball_x, int ball_y, int mod_ball_x, int mod_ball_y, int mod_ia){
    int score = 0;
    
    do{
        draw(screen);
        input(&iniplayer, &endplayer, &iniia, &endia, &ball_x, &ball_y, &mod_ball_x, &mod_ball_y, &mod_ia, &score);
        update(screen, iniplayer, endplayer, iniia, endia, ball_x, ball_y); 
        usleep(64000);
    }while(score == 0);
}

void inicio(char screen[HEIGHT][WIDTH], int iniplayer, int endplayer, int iniia, int endia, int ball_x, int ball_y, int mod_ball_x, int mod_ball_y, int mod_ia){
    border(screen);
    raquetPlayer(screen, iniplayer, endplayer);
    raquetIa(screen, iniia, endia);
    ball(screen, ball_x, ball_y);

    gameLoop(screen, iniplayer, endplayer, iniia, endia, ball_x, ball_y, mod_ball_x, mod_ball_y, mod_ia);
}

int main(){
    char screen[HEIGHT][WIDTH];

    int iniplayer = HEIGHT / 2 - 2;
    int endplayer = HEIGHT / 2 + 2;

    int iniia = HEIGHT / 2 - 6;
    int endia = HEIGHT / 2 + 6;

    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;

    int mod_ball_x = -1;
    int mod_ball_y = -1;
    int mod_ia = -1;

    inicio(screen, iniplayer, endplayer, iniia, endia, ball_x, ball_y, mod_ball_x, mod_ball_y, mod_ia);

    return 0;
}