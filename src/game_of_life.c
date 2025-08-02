
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#define HEIGHT 25
#define WIDTH 80
#define DELAY 10000

void play_field();
void update_play_field();
int logic();
void commands();

int main() {
    initscr(); // Инициализация ncurses, создание окна
    curs_set(0);
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    int delay = DELAY;
    
    commands();
    update_play_field();
    play_field();
    napms(delay);
    
    endwin();

    return 0;
}

void commands() { //способ обработки клавиш в ncurses с регулировкой скорости
    int ch = getch();

        if (ch == 'A' || ch == 'a') {  // ускоряет программу
            delay -= 100000;
        } else if (ch == 'Z' || ch == 'z') {  // замедляет программу
            delay += 100000;
        }
        else if (ch == ' ')
        {
            endwin();
            exit(0);
        }
