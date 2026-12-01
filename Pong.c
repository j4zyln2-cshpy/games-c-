#include <stdio.h>
#include <conio.h>
#include <windows.h>

#define ANCHO 40
#define ALTO 15

int main() {
	system("title Pong")
    int bx = ANCHO / 2, by = ALTO / 2;
    int dx = 1, dy = 1;
    int p1 = ALTO / 2 - 2, p2 = ALTO / 2 - 2;
    int s1 = 0, s2 = 0;

    while (1) {
        if (_kbhit()) {
            char tecla = _getch();
            if ((tecla == 'w' || tecla == 'W') && p1 > 0) p1--;
            if ((tecla == 's' || tecla == 'S') && p1 < ALTO - 4) p1++;
            if (tecla == 27) break; // esc para salir, 72 = w, 80 = s, 75 = a, 77 = d; //porque le ponía punto y coma a un comentario xD
        }

        bx += dx;
        by += dy;

        if (by <= 0 || by >= ALTO - 1) dy = -dy;
        if (bx == 2 && by >= p1 && by <= p1 + 3) dx = -dx;
        if (bx == ANCHO - 3 && by >= p2 && by <= p2 + 3) dx = -dx;

        // ia simple que no es una mierda
        if (p2 + 2 < by && p2 < ALTO - 4) p2++;
        else if (p2 + 2 > by && p2 > 0) p2--;

        if (bx <= 0) { s2++; bx = ANCHO / 2; by = ALTO / 2; }
        if (bx >= ANCHO - 1) { s1++; bx = ANCHO / 2; by = ALTO / 2; }

        COORD coord = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

        printf("PONG (W/S mover, ESC salir) | %d - %d\n", s1, s2);
        for (int y = 0; y < ALTO; y++) {
            for (int x = 0; x < ANCHO; x++) {
                if (x == bx && y == by) printf("O");
                else if (x == 1 && y >= p1 && y <= p1 + 3) printf("|");
                else if (x == ANCHO - 2 && y >= p2 && y <= p2 + 3) printf("|");
                else if (y == 0 || y == ALTO - 1) printf("-");
                else printf(" ");
            }
            printf("\n");
        }
        Sleep(50);
    }
    return 0;
}
