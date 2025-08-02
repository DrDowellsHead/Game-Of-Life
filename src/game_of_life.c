#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#define HEIGHT 25
#define WIDTH 80
#define DELAY 10000

void play_field();
void update_play_field();
int logic();
int commands();

int main() {
    initscr(); // Инициализация ncurses, создание окна
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    int delay = DELAY;

    // Тут будет чтение клавиш управления
    
    update_play_field();
    play_field();
    napms(delay);
    
    endwin();

    return 0;
}

// Создание игрового поля
void play_field() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, grid[y][x] ? '0' : '1'); // grid - состояние поля из функции начального состояния клетки
        }
    }
    refresh();
}

// Обновление игрового поля
void update_play_field() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(y, x);
            // Реализация логики правил игры
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // grid - состояние поля из функции начального состояния клетки
            // new_grid - новое состояние поля
            grid[y][x] = new_grid[y][x];
        }
    }
}