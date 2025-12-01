#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 15
#define COLS 30
#define MAX_LEN 20
int main() {
    int board[ROWS][COLS];
    int snakeX[MAX_LEN], snakeY[MAX_LEN]; 
    int snakeLen = 3;                    

    char move;
    int foodX, foodY;

    srand(time(NULL));

    snakeX[0] = ROWS/2;  
    snakeY[0] = COLS/2;

    snakeX[1] = snakeX[0];
    snakeY[1] = snakeY[0] - 1;

    snakeX[2] = snakeX[0];
    snakeY[2] = snakeY[0] - 2;

    foodX = rand() % ROWS;
    foodY = rand() % COLS;

    while (1) {
   
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                board[i][j] = 0;

        for (int i = 0; i < snakeLen; i++)
            board[snakeX[i]][snakeY[i]] = 1;

        board[foodX][foodY] = 2;

        system("clear"); 
        printf("=== SIMPLE SNAKE GAME (Growing Version) ===\n");
        printf("Use W A S D to move | Q to quit\n\n");

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == 1) printf("O");
                else if (board[i][j] == 2) printf("X");
                else printf(".");
            }
            printf("\n");
        }
        printf("\nMove: ");
        scanf(" %c", &move);

        if (move == 'q' || move == 'Q') break;

        for (int i = snakeLen - 1; i > 0; i--) {
            snakeX[i] = snakeX[i - 1];
            snakeY[i] = snakeY[i - 1];
        }
        if (move == 'w' || move == 'W') snakeX[0]--;
        else if (move == 's' || move == 'S') snakeX[0]++;
        else if (move == 'a' || move == 'A') snakeY[0]--;
        else if (move == 'd' || move == 'D') snakeY[0]++;
        else continue;

        if (snakeX[0] < 0 || snakeX[0] >= ROWS ||
            snakeY[0] < 0 || snakeY[0] >= COLS) {
            printf("\nGAME OVER! You hit the wall.\n");
            break;
        }
        for (int i = 1; i < snakeLen; i++) {
            if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
                printf("\nGAME OVER! You bit yourself.\n");
            }
        }
        if (snakeX[0] == foodX && snakeY[0] == foodY) {
            snakeLen++;
            foodX = rand() % ROWS;
            foodY = rand() % COLS;
        }
    }
    return 0;
}