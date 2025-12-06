#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

/* fast clear screen without flicker */
void clear_screen_fast() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(h, pos);
}

int main() {
    system("color 4F");
    srand(time(0));

    int x = 1;                      // player position lane
    int step = 0;                   // vertical obstacle position
    int obstaclePos = rand() % 3;   // lane 0–2

    while (1) {

        // ---- INPUT ----
        if (_kbhit()) {
            int ch = _getch();

            // Arrow keys come as two characters in Dev-C++
            if (ch == 0 || ch == 224) {
                ch = _getch();      // get second code

                if (ch == 75 && x > 0)       // LEFT
                    x--;
                if (ch == 77 && x < 2)       // RIGHT
                    x++;
            }
        }

        // ---- DRAW GAME ----
        clear_screen_fast();
        printf("|--- --- ---|\n");

        for (int i = 0; i < 10; i++) {
            if (i == step) {
                if (obstaclePos == 0)
                    printf("| %c        |\n", 153);
                else if (obstaclePos == 1)
                    printf("|     %c    |\n", 153);
                else if (obstaclePos == 2)
                    printf("|        %c |\n", 153);
            } else {
                printf("|           |\n");
            }
        }

        // ---- PLAYER ----
        if (x == 0)
            printf("| %c         |\n", 35);
        else if (x == 1)
            printf("|     %c     |\n", 35);
        else if (x == 2)
            printf("|        %c  |\n", 35);

        // ---- COLLISION ----
        if (step == 10 && x == obstaclePos) {
            printf("\nGAME OVER!\n");
            break;
        }

        Sleep(120);

        // Move obstacle down
        step++;

        // Reset for next obstacle
        if (step > 10) {
            step = 0;
            obstaclePos = rand() % 3;
        }
    }

    return 0;
}
