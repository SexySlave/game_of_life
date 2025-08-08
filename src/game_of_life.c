#include <ncurses.h>
#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25

void input_matrix(char matrix[HEIGHT][WIDTH]);  // функция для ввода матрицы(в нашем случае будет
                                                // перенаправления ввода данных из файла)
// функция для подсчёта соседей
int neighbours(char mtr[HEIGHT][WIDTH], int i, int j);
// функция для увеличения скорости
int new_change_speed(char key, int *end_game, int time_sec);
void output_matrix(char mtr[HEIGHT][WIDTH]);
void change_mtr(char mtr[HEIGHT][WIDTH]);
void init_ncurses();

int main() {
    char matrix1[HEIGHT][WIDTH];
    input_matrix(matrix1);

    init_ncurses();

    int end_game = 1;
    int time_milsec = 11;
    while (end_game == 1) {
        clear();  // для очистки экрана, чтобы записывать новые результаты во время игры
        output_matrix(matrix1);
        attron(COLOR_PAIR(3));
        printw("Speed of simulation: %i\n", 21 - time_milsec);
        attroff(COLOR_PAIR(3));
        char key = getch();

        // увеличение/уменьшение задержки при нажатии на клавиши
        time_milsec = new_change_speed(key, &end_game, time_milsec);
        napms(time_milsec * 10);

        // функция для обновления матриц
        change_mtr(matrix1);
        refresh();  // для ускорения вывода на экран
    }
    endwin();
    return 0;
}

void init_ncurses() {
    freopen("/dev/tty", "r", stdin);
    initscr();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_BLUE, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_BLACK);
}

void output_matrix(char mtr[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (mtr[i][j] == 'O') {
                attron(COLOR_PAIR(1));
                printw("%c", mtr[i][j]);
                attroff(COLOR_PAIR(1));
            } else {
                attron(COLOR_PAIR(2));
                printw("%c", mtr[i][j]);
                attron(COLOR_PAIR(2));
            }
        }
        printw("\n");
    }
}

void input_matrix(char mtr[HEIGHT][WIDTH]) {
    char enter;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            enter = getchar();
            if (enter == '\'' || enter == 'O') {
                mtr[i][j] = enter;
            } else
                j--;
        }
    }
}

int new_change_speed(char key, int *end_game, int time_milsec) {
    // увеличение/уменьшение скорости/завершение игры
    // задержка не может быть отрицательной
    if (key == 'a' && time_milsec > 1) {
        time_milsec = time_milsec - 1;  // поставила минимальное время задержки
    } else if (key == 'z' && time_milsec < 20) {
        time_milsec = time_milsec + 1;
    } else if (key == ' ') {  // space bar для завершения игры
        *end_game = 0;
    }
    return time_milsec;
}

int neighbours(char mtr[HEIGHT][WIDTH], int i, int j) {
    int res = 0;

    for (int ni = i - 1; ni <= i + 1; ni++) {
        int ii = (ni + HEIGHT) % HEIGHT;
        for (int nj = j - 1; nj <= j + 1; nj++) {
            int jj = (nj + WIDTH) % WIDTH;
            if ((ii != i || jj != j) && mtr[ii][jj] == 'O') res++;
        }
    }

    return res;
}

void change_mtr(char mtr[HEIGHT][WIDTH]) {
    char new_mtr[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int sum = neighbours(mtr, i, j);
            if (mtr[i][j] == 'O' && (sum == 2 || sum == 3)) {
                new_mtr[i][j] = 'O';
            } else if (mtr[i][j] == '\'' && (sum == 3)) {
                new_mtr[i][j] = 'O';
            } else {
                new_mtr[i][j] = '\'';
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mtr[i][j] = new_mtr[i][j];
        }
    }
}
