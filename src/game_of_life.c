#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#define WIDTH 80
#define HIGH 25
#define SPEED 22
#define DELAY 70

void logic(int **matix, int n, int m);

void kill_res(int **matrix, int **new_matrix, int x, int y, int n, int m);
void draw(int **matrix, int n, int m, int speed);

void commands(int *delay, int *speed, int *flag);
void config(int **matrix, int n, int m);

int main() {
    initscr();
    curs_set(0);
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_RED, COLOR_RED);
    init_pair(2, COLOR_YELLOW, COLOR_YELLOW);
    init_pair(3, COLOR_MAGENTA, COLOR_MAGENTA);

    int n = HIGH, m = WIDTH, delay = DELAY, speed = SPEED, flag = 1;
    int **matrix = malloc(n * sizeof(int *));
    int *values = calloc(m * n, sizeof(int));
    for (int i = 0; i < n; i++) {
        matrix[i] = values + m * i;
    }
    config(matrix, n, m);
    freopen("/dev/tty", "r", stdin);

    while (flag) {
        commands(&delay, &speed, &flag);
        logic(matrix, n, m);
        draw(matrix, n, m, speed);

        napms(delay);
    }

    free(values);
    free(matrix);
    endwin();
    exit(0);

    return 0;
}
void logic(int **matrix, int n, int m) {
    int **new_matrix = (int **)malloc(n * sizeof(int *));
    int *values_new = calloc(m * n, sizeof(int));
    for (int i = 0; i < n; i++) {
        new_matrix[i] = values_new + m * i;
    }
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < m; x++) {
            kill_res(matrix, new_matrix, x, y, n, m);
        }
    }
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < m; x++) {
            matrix[y][x] = new_matrix[y][x];
        }
    }
    free(values_new);
    free(new_matrix);
}

void kill_res(int **matrix, int **new_matrix, int x, int y, int n, int m) {
    int counter = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (!(dy == 0 && dx == 0)) {
                int toro_y = (dy + y + n) % n;
                int toro_x = (dx + x + m) % m;
                if (matrix[toro_y][toro_x]) {
                    counter++;
                }
            }
        }
    }
    if (matrix[y][x]) {
        if (counter == 2 || counter == 3) {
            new_matrix[y][x] = 1;
        } else {
            new_matrix[y][x] = 0;
        }
    } else {
        if (counter == 3)
            new_matrix[y][x] = 1;
        else
            new_matrix[y][x] = 0;
    }
}

void draw(int **matrix, int n, int m, int speed) {
    clear();
    if (speed > 1 && speed < 25) mvprintw(HIGH + 3, WIDTH / 2 - 5, "speed: %d", speed);
    if (speed == 1) mvprintw(HIGH + 3, WIDTH / 2 - 5, "speed: min");
    if (speed == 25) mvprintw(HIGH + 3, WIDTH / 2 - 5, "speed: max");

    for (int y = 0; y < n; y++) {
        for (int x = 0; x < m; x++) {
            if (matrix[y][x] == 0) {
                mvaddch(y + 1, x + 1, ' ');

            } else {
                if (speed < 10) mvaddch(y + 1, x + 1, ACS_CKBOARD | COLOR_PAIR(1));
                if (speed >= 10 && speed < 20) mvaddch(y, x, ACS_CKBOARD | COLOR_PAIR(2));
                if (speed >= 20) mvaddch(y + 1, x + 1, ACS_CKBOARD | COLOR_PAIR(3));
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        mvaddch(i, 0, ACS_VLINE);
        mvaddch(i, WIDTH + 1, ACS_VLINE);
    }
    for (int i = 0; i <= m + 1; i++) {
        if (i == 0 || i == WIDTH + 1) {
            mvaddch(0, i, ACS_DIAMOND);
            mvaddch(HIGH + 1, i, ACS_DIAMOND);

        } else {
            mvaddch(0, i, ACS_HLINE);
            mvaddch(HIGH + 1, i, ACS_HLINE);
        }
    }
}

void commands(int *delay, int *speed, int *flag) {
    int ch = getch();
    if (ch == ERR) return;

    if (ch == 'A' || ch == 'a') {
        if (*delay > 10) {
            *delay -= 20;
            *speed += 1;
        } else {
            *delay = 10;
        }
    } else if (ch == 'Z' || ch == 'z') {
        if (*delay < 490) {
            *delay += 20;
            *speed -= 1;
        } else {
            *delay = 490;
        }
    } else if (ch == ' ') {
        *flag = 0;
    }
}

void config(int **matrix, int n, int m) {
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < m;) {
            char c;
            if (scanf("%c", &c) == 1) {
                if (c == '0' || c == '1') {
                    matrix[y][x] = c - '0';
                    x++;
                }
            } else {
                matrix[y][x] = 0;
                x++;
            }
        }
    }
}