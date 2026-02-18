#include <stdio.h>

void drawTable(int racketRight, int racketLeft, int ballX, int ballY, int leftPoints, int rightPoints);

int main() {
    int racketRight = 12, racketLeft = 12, ballX = 40, ballY = 12, dx = 1, dy = 1, rightPoints = 0,
        leftPoints = 0;

    while (rightPoints < 21 && leftPoints < 21) {
        printf("\033c");
        drawTable(racketRight, racketLeft, ballX, ballY, leftPoints, rightPoints);

        char c;
        scanf("%c", &c);
        if (c == ' ' || c == 'A' || c == 'Z' || c == 'K' || c == 'M') {
            if (c == 'A' && racketLeft > 1) racketLeft--;
            if (c == 'Z' && racketLeft < 21) racketLeft++;
            if (c == 'K' && racketRight > 1) racketRight--;
            if (c == 'M' && racketRight < 21) racketRight++;
            if (ballY == 23) dy = -dy;
            if (ballY == 1) dy = -dy;
            if (ballX == 5) {
                if ((racketLeft - ballY == 0 || racketLeft - ballY == 1) && dy == 1) {
                    dx = -dx;
                }
                if ((ballY - (racketLeft + 2) == 0 || ballY - (racketLeft + 2) == 1) && dy == -1) {
                    dx = -dx;
                }
                if (racketLeft + 1 - ballY == 0) {
                    dx = -dx;
                }
            }
            if (ballX == 74) {
                if ((racketRight - ballY == 1 || racketRight - ballY == 0) && dy == 1) {
                    dx = -dx;
                }
                if ((ballY - (racketRight + 2) == 0 || ballY - (racketRight + 2) == 1) && dy == -1) {
                    dx = -dx;
                }
                if (racketRight + 1 - ballY == 0) {
                    dx = -dx;
                }
            }
            ballX += dx;
            ballY += dy;
            if (ballX == 0 || ballX == 80) {
                if (ballX == 0) {
                    rightPoints++;
                }
                if (ballX == 80) {
                    leftPoints++;
                }

                ballX = 40;
                ballY = 12;
                dx = -dx;
            }
        }
    }

    (leftPoints > rightPoints) ? printf("Победа левого игрока") : printf("Победа правого игрока");

    return 0;
}

void drawTable(int racketRight, int racketLeft, int ballX, int ballY, int leftPoints, int rightPoints) {
    printf("%40d : %d\n", leftPoints, rightPoints);

    for (int y = 0; y < 25; y++) {
        for (int x = 0; x < 80; x++) {
            if (y == 0 || y == 24) {
                printf("-");
            } else if (x == 0 || x == 79) {
                printf("|");
            } else if (x == ballX && y == ballY) {
                printf("O");
            } else if (x == 4 && y >= racketLeft && y < racketLeft + 3) {
                printf("|");
            } else if (x == 75 && y >= racketRight && y < racketRight + 3) {
                printf("|");
            } else if (x == 40 && y % 2 == 0) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}
