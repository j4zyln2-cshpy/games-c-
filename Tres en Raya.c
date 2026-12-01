#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> //no tiene nada que ver pero bueno xD

char tablero[3][3];

void inicializar() {
    char c = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            tablero[i][j] = c++; //seria épico en c++ ya que lo hice en devc++;
}

void dibujar() {
    system("cls");
    printf("TRES EN RAYA \n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", tablero[i][0], tablero[i][1], tablero[i][2]);
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

char verificarGanador() {
    for (int i = 0; i < 3; i++) {
        if (tablero[i][0] == tablero[i][1] && tablero[i][1] == tablero[i][2]) return tablero[i][0];
        if (tablero[0][i] == tablero[1][i] && tablero[1][i] == tablero[2][i]) return tablero[0][i];
    }
    if (tablero[0][0] == tablero[1][1] && tablero[1][1] == tablero[2][2]) return tablero[0][0];
    if (tablero[0][2] == tablero[1][1] && tablero[1][1] == tablero[2][0]) return tablero[0][2];
    return ' ';
}

int main() {
	system("title Tres en Raya:")
    srand(time(NULL));
    inicializar();
    int jugadas = 0, pos;
    char ganador = ' ';

    while (jugadas < 9 && ganador == ' ') {
        dibujar();
        if (jugadas % 2 == 0) {
            printf("Tu turno (X). Elige casilla (1-9): ");
            scanf("%d", &pos);
            int f = (pos - 1) / 3, c = (pos - 1) % 3;
            if (pos >= 1 && pos <= 9 && tablero[f][c] != 'X' && tablero[f][c] != 'O') {
                tablero[f][c] = 'X';
                jugadas++;
            }
        } else {
            int f, c;
            do {
                f = rand() % 3;
                c = rand() % 3;
            } while (tablero[f][c] == 'X' || tablero[f][c] == 'O');
            tablero[f][c] = 'O';
            jugadas++;
        }
        ganador = verificarGanador();
    }

    dibujar();
    if (ganador != ' ') printf("Gana %c!\n", ganador);
    else printf("Empate!\n");
    return 0;
} //six seven... SIX SEVEN
