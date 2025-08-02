#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#define HEIGHT 25
#define WIDTH 80
#define DELAY 10000

void play_field();
void update_play_field();
int logic(int **matix, int n, int m);
void kill_res_central(int **matrix, int **new_matrix, int x, int y, int n, int m);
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
    matrix[5][25] = 1;
    matrix[5][26] = 1;
    matrix[6][25] = 1;
    matrix[5][26] = 1;
    matrix[5][35] = 1;
    matrix[6][35] = 1;
    matrix[7][35] = 1;
    matrix[4][36] = 1;
    matrix[8][36] = 1;
    matrix[3][37] = 1;
    matrix[9][37] = 1;
    matrix[3][38] = 1;
    matrix[9][38] = 1;
    matrix[6][39] = 1;
    matrix[4][40] = 1;
    matrix[8][40] = 1;
    matrix[5][41] = 1;
    matrix[6][41] = 1;
    matrix[7][41] = 1;
    matrix[6][42] = 1;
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

void logic(int **matrix, int n, int m) {
  int **new_matrix = (int **)malloc(n * sizeof(int *));
  int *values_new = calloc(m * n, sizeof(int));
  for (int i = 0; i < n; i++) {
    new_matrix[i] = values_new + n * i;
  }
  for (int y = 0; y < n; y++) {
    for (int x = 0; x < m; x++) {
      kill_res_central(matrix, new_matrix, x, y, n, m);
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

void kill_res_central(int **matrix, int **new_matrix, int x, int y, int n,
                      int m) {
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

void draw(int **matrix, int n, int m) {
  clear();
  for (int y = 0; y < n; y++) {
    for (int x = 0; x < m; x++) {
      if (matrix[y][x] == 0) {
        mvaddch(y, x, ' ');

      } else {
        mvaddch(y, x, '*');
      }
    }
  }
}
