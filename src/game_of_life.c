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
