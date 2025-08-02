#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#define WIDTH 80
#define HIGH 25

void logic(int **matix, int n, int m);

void kill_res_central(int **matrix, int **new_matrix, int x, int y, int n,
                      int m);
void draw(int **matrix, int n, int m);

void commands(int *delay);
void config(int **matrix,int  n, int  m);



int main() {
  initscr();
  curs_set(0);
  noecho();
  nodelay(stdscr, TRUE);
//   timeout(1);

  int n = HIGH, m = WIDTH, delay = 200;
  int **matrix = malloc(n * sizeof(int *));
  int *values = calloc(m * n, sizeof(int));
  for (int i = 0; i < n; i++) {
    matrix[i] = values + m * i;
  }

  config(matrix, n, m);

//   matrix[5][25] = 1;
//   matrix[5][26] = 1;
//   matrix[6][25] = 1;
//   matrix[5][26] = 1;
//   matrix[5][35] = 1;
//   matrix[6][35] = 1;
//   matrix[7][35] = 1;
//   matrix[4][36] = 1;
//   matrix[8][36] = 1;
//   matrix[3][37] = 1;
//   matrix[9][37] = 1;
//   matrix[3][38] = 1;
//   matrix[9][38] = 1;
//   matrix[6][39] = 1;
//   matrix[4][40] = 1;
//   matrix[8][40] = 1;
//   matrix[5][41] = 1;
//   matrix[6][41] = 1;
//   matrix[7][41] = 1;
//   matrix[6][42] = 1;

  while (1) {
    commands(&delay);
    logic(matrix, n, m);
    draw(matrix, n, m);
    
    napms(delay);

  }

  free(values);
  free(matrix);

}
void logic(int **matrix, int n, int m) {
  int **new_matrix = (int **)malloc(n * sizeof(int *));
  int *values_new = calloc(m * n, sizeof(int));
  for (int i = 0; i < n; i++) {
    new_matrix[i] = values_new + m * i;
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

void commands(int *delay) { //способ обработки клавиш в ncurses с регулировкой скорости
    int ch = getch();

    if (ch == 'A' || ch == 'a') {  // ускоряет программу
        if (*delay > 60) {
            *delay -= 50;
        } else {
            *delay = 50;
        }
    } else if (ch == 'Z' || ch == 'z') {  // замедляет программу
        if (*delay < 60) {
            *delay += 50;
        } else {
            *delay = 2000;
        }
    }
    else if (ch == ' ')
    {
        endwin();
        exit(0);   
    }
}




void config(int **matrix, int n, int m) {
    // Временное отключение ncurses для чтения из stdin
    def_prog_mode();
    endwin();

    // Чтение конфигурации
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < m; ) {
            char c;
            if (scanf("%c", &c) == 1) {
                if (c == '0' || c == '1') {
                    matrix[y][x] = c - '0';
                    x++;
                }
                // Пропускаем символы перевода строки
            } else {
                // Если ввод закончился раньше времени
                matrix[y][x] = 0;
                x++;
            }
        }
    }

    // Возвращаем ncurses
    reset_prog_mode();
    refresh();
}