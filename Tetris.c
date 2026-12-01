#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define W 12
#define H 20

int tablero[H][W] = {0};
int piezas[5][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, // I
    {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}}, // O
    {{0,0,0,0},{0,1,0,0},{1,1,1,0},{0,0,0,0}}, // T
    {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}}, // Z
    {{0,0,0,0},{1,0,0,0},{1,1,1,0},{0,0,0,0}}  // L
};

int pieza[4][4], px = 4, py = 0, puntos = 0;

void nuevaPieza() {
    int id = rand() % 5;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            pieza[i][j] = piezas[id][i][j];
    px = 4; py = 0;
}

int colision(int nx, int ny, int p[4][4]) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (p[i][j]) {
                int x = nx + j, y = ny + i;
                if (x < 0 || x >= W || y >= H || (y >= 0 && tablero[y][x])) return 1;
            }
    return 0;
}

void rotar() {
    int temp[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            temp[j][3 - i] = pieza[i][j];
    if (!colision(px, py, temp))
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                pieza[i][j] = temp[i][j];
}

void fijar() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (pieza[i][j] && py + i >= 0)
                tablero[py + i][px + j] = 1;

    for (int i = H - 1; i >= 0; i--) {
        int llena = 1;
        for (int j = 0; j < W; j++) if (!tablero[i][j]) llena = 0;
        if (llena) {
            puntos += 100;
            for (int k = i; k > 0; k--)
                for (int j = 0; j < W; j++) tablero[k][j] = tablero[k - 1][j];
            i++;
        }
    }
}

int main() {
	system("title Tetris");
    srand(time(NULL));
    nuevaPieza();
    int tick = 0;

    while (1) {
        if (_kbhit()) {
            char t = _getch();
            if ((t == 'a' || t == 'A') && !colision(px - 1, py, pieza)) px--;
            if ((t == 'd' || t == 'D') && !colision(px + 1, py, pieza)) px++;
            if ((t == 's' || t == 'S') && !colision(px, py + 1, pieza)) py++;
            if (t == 'w' || t == 'W') rotar();
        }

        if (++tick % 5 == 0) {
            if (!colision(px, py + 1, pieza)) py++;
            else {
                fijar();
                nuevaPieza();
                if (colision(px, py, pieza)) break; // Game Over
            }
        }

        COORD c = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
        printf("TETRIS (A/D/S/W) | Puntos: %d\n", puntos);

        for (int i = 0; i < H; i++) {
            printf("|");
            for (int j = 0; j < W; j++) {
                int activo = 0;
                if (i >= py && i < py + 4 && j >= px && j < px + 4 && pieza[i - py][j - px]) activo = 1;
                printf("%c", (tablero[i][j] || activo) ? '#' : ' ');
            }
            printf("|\n");
        }
        Sleep(60);
    }
    printf("GAME OVER! Puntos finales: %d\n", puntos);
    return 0;
}
