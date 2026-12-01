#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8
#define MINAS 10

char real[N][N], visible[N][N];

void iniciar() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            real[i][j] = '0';
            visible[i][j] = '#';
        }

    int puestas = 0;
    while (puestas < MINAS) {
        int f = rand() % N, c = rand() % N;
        if (real[f][c] != '*') {
            real[f][c] = '*';
            puestas++;
            for (int df = -1; df <= 1; df++)
                for (int dc = -1; dc <= 1; dc++)
                    if (f + df >= 0 && f + df < N && c + dc >= 0 && c + dc < N && real[f + df][c + dc] != '*')
                        real[f + df][c + dc]++;
        }
    }
}

void mostrar(int revelar) {
    system("cls");
    printf("   0 1 2 3 4 5 6 7\n  -----------------\n");
    for (int i = 0; i < N; i++) {
        printf("%d| ", i);
        for (int j = 0; j < N; j++)
            printf("%c ", revelar ? real[i][j] : visible[i][j]);
        printf("\n");
    }
}

void destapar(int f, int c) {
    if (f < 0 || f >= N || c < 0 || c >= N || visible[f][c] != '#') return;
    visible[f][c] = real[f][c];
    if (real[f][c] == '0') {
        for (int df = -1; df <= 1; df++)
            for (int dc = -1; dc <= 1; dc++)
                destapar(f + df, c + dc);
    }
}

int main() {
    srand(time(NULL));
    iniciar();
    int f, c, perdio = 0;

    while (!perdio) {
        mostrar(0);
        printf("\nIngresa fila y columna (ej. 2 3): ");
        scanf("%d %d", &f, &c);
        if (f < 0 || f >= N || c < 0 || c >= N) continue;

        if (real[f][c] == '*') {
            perdio = 1;
            mostrar(1);
            printf("\nBOOM! Pisaste una mina, por marico.\n");
        } else {
            destapar(f, c);
            int ocultas = 0;
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    if (visible[i][j] == '#') ocultas++;
            if (ocultas == MINAS) {
                mostrar(1);
                printf("QUE MIERDA? GANASTE XDDDD.\n");
                break;
            }
        }
    }
    return 0;
}
