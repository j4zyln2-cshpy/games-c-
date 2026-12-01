#include <stdio.h>
#include <conio.h>
#include <windows.h>

#define FILAS 11
#define COLS 21

char mapa[FILAS][COLS + 1] = {
    "#####################",
    "#@  #       #       #",
    "# # # ##### # ##### #",
    "# #   #           # #",
    "# ##### ######### # #",
    "#         s      # # #",
    "######### ##### ### #",
    "#         #   #   # #",
    "# ######### # ### # #",
    "#           #     #S#",
    "#####################" //truqueado imposible... SEEEE
};

int main() {
    int px = 1, py = 1;

    while (1) {
        COORD c = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);

        printf("LABERINTO: Llega a la 'S' (W/A/S/D)\n\n");
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (i == py && j == px) printf("@");
                else if (mapa[i][j] == '@') printf(" ");
                else printf("%c", mapa[i][j]);
            }
            printf("\n");
        }

        if (mapa[py][px] == 'S') {
            printf("Tamare. Escapaste del laberinto.\n");
            break;
        }

        char tecla = _getch();
        int nx = px, ny = py;
        if (tecla == 'w' || tecla == 'W') ny--;
        if (tecla == 's' || tecla == 'S') ny++;
        if (tecla == 'a' || tecla == 'A') nx--;
        if (tecla == 'd' || tecla == 'D') nx++;

        if (mapa[ny][nx] != '#') {
            px = nx;
            py = ny;
        }
    }
    return 0;
}
