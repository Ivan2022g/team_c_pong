#include <ncurses.h>

#define WIDTH 82
#define HEIGHT 27

#define LEFT_RACKET_X 1
#define RIGHT_RACKET_X 80

#define RACKET_SIZE 3
#define WIN_SCORE 1  // TODO test

#define LR_UP_BTN_1 'a'
#define LR_UP_BTN_2 'A'
#define LR_DOWN_BTN_1 'z'
#define LR_DOWN_BTN_2 'Z'

#define RR_UP_BTN_1 'k'
#define RR_UP_BTN_2 'K'
#define RR_DOWN_BTN_1 'm'
#define RR_DOWN_BTN_2 'M'

#define BALL_SYMBOL 'o'
#define RACKET_SYMBOL '|'
#define WALL_HORIZONTAL_SYMBOL '#'
#define WALL_VERTICAL_SYMBOL '|'
#define EMPTY_SYMBOL ' '

#define NEW_LINE '\n'

#define PLAYER_1_WIN_MSG "Player 1 wins!\n"
#define PLAYER_2_WIN_MSG "Player 2 wins!\n"

#define CADR_DELAY 120

void ClearScreen(void);

/*
 * Возвращает стартовую координату ракетки
 */
int InitRacketY(void);

/*
 * Перемещает левую ракетку вверх или вниз
 * Возвращает новую координату центра ракетки
 */
int MoveLeftRacket(int racket_y, char action);

/*
 * Перемещает правую ракетку вверх или вниз
 * Возвращает новую координату центра ракетки
 */
int MoveRightRacket(int racket_y, char action);

/*
 * Вычисляет новую координату мяча по оси X
 * Возвращает новое значение X
 */
int NextBallX(int ball_x, int dx);

/*
 * Вычисляет новую координату мяча по оси Y
 * Возвращает новое значение Y
 */
int NextBallY(int ball_y, int dy);

/*
 * Проверяет столкновение мяча с верхней или нижней стенкой
 * Возвращает новое направление по оси Y
 */
int BounceVertical(int ball_y, int dy);

/*
 * Проверяет столкновение мяча с левой ракеткой
 * Возвращает новое направление по оси X
 */
int BounceLeftRacket(int ball_x, int ball_y, int left_racket_y, int dx);

/*
 * Проверяет столкновение мяча с правой ракеткой
 * Возвращает новое направление по оси X
 */
int BounceRightRacket(int ball_x, int ball_y, int right_racket_y, int dx);

/*
 * Проверяет выход мяча за левую границу поля
 * Возвращает 1, если забит гол, иначе 0
 */
int IsGoalLeft(int ball_x);

/*
 * Проверяет выход мяча за правую границу поля
 * Возвращает 1 если забит гол, иначе 0
 */
int IsGoalRight(int ball_x);

/*
 * Возвращает стартовую координату X мяча
 */
int ResetBallX(void);

/*
 * Возвращает стартовую координату Y мяча
 */
int ResetBallY(void);

/*
 * Проверяет окончание игры
 * Возвращает 1, если один из игроков набрал WIN_SCORE
 */
int HasWinner(int left_score, int right_score);

/*
 * Определяет символ для текущей клетки поля
 * Возвращает символ для вывода
 */
char GetCellSymbol(int x, int y, int ball_x, int ball_y, int left_racket_y, int right_racket_y);

/*
 * Выводит игровое поле и текущий счет
 */
void DrawField(int ball_x, int ball_y, int left_racket_y, int right_racket_y, int left_score,
               int right_score);

/*
 * Считывает действие игрока
 * Возвращает введенный символ
 */
char ReadAction(void);

/*
 * Инициализация
 */
void Initialize();

int main(void) {
    Initialize();

    int left_racket_y = InitRacketY();
    int right_racket_y = InitRacketY();

    int ball_x = ResetBallX();
    int ball_y = ResetBallY();

    int dx = 1;
    int dy = 1;

    int left_score = 0;
    int right_score = 0;

    while (!HasWinner(left_score, right_score)) {
        ClearScreen();

        DrawField(ball_x, ball_y, left_racket_y, right_racket_y, left_score, right_score);

        char action = ReadAction();

        left_racket_y = MoveLeftRacket(left_racket_y, action);
        right_racket_y = MoveRightRacket(right_racket_y, action);

        dx = BounceLeftRacket(ball_x, ball_y, left_racket_y, dx);
        dx = BounceRightRacket(ball_x, ball_y, right_racket_y, dx);
        dy = BounceVertical(ball_y, dy);

        ball_x = NextBallX(ball_x, dx);
        ball_y = NextBallY(ball_y, dy);

        if (IsGoalLeft(ball_x)) {
            right_score++;
            ball_x = ResetBallX();
            ball_y = ResetBallY();
            dx = 1;
            dy = 1;
        }

        if (IsGoalRight(ball_x)) {
            left_score++;
            ball_x = ResetBallX();
            ball_y = ResetBallY();
            dx = -1;
            dy = 1;
        }
    }

    if (left_score >= WIN_SCORE) {
        printf("%s", PLAYER_1_WIN_MSG);
    } else {
        printf("%s", PLAYER_2_WIN_MSG);
    }
    endwin();
    return 0;
}

void Initialize() {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
}

void ClearScreen(void) { clear(); }

int InitRacketY(void) { return HEIGHT / 2; }

int MoveLeftRacket(int racket_y, char action) {
    if (action == LR_UP_BTN_1 || action == LR_UP_BTN_2) {
        if (racket_y - 1 > 1) {
            racket_y--;
        }
    }

    if (action == LR_DOWN_BTN_1 || action == LR_DOWN_BTN_2) {
        if (racket_y + 1 < HEIGHT - 2) {
            racket_y++;
        }
    }

    return racket_y;
}

int MoveRightRacket(int racket_y, char action) {
    if (action == RR_UP_BTN_1 || action == RR_UP_BTN_2) {
        if (racket_y - 1 > 1) {
            racket_y--;
        }
    }

    if (action == RR_DOWN_BTN_1 || action == RR_DOWN_BTN_2) {
        if (racket_y + 1 < HEIGHT - 2) {
            racket_y++;
        }
    }

    return racket_y;
}

int NextBallX(int ball_x, int dx) { return ball_x + dx; }

int NextBallY(int ball_y, int dy) { return ball_y + dy; }

int BounceVertical(int ball_y, int dy) {
    if (ball_y <= 1 || ball_y >= HEIGHT - 2) {
        dy = -dy;
    }
    return dy;
}

int BounceLeftRacket(int ball_x, int ball_y, int left_racket_y, int dx) {
    if (ball_x == LEFT_RACKET_X + 1 && ball_y >= left_racket_y - 1 && ball_y <= left_racket_y + 1) {
        dx = -dx;
    }
    return dx;
}

int BounceRightRacket(int ball_x, int ball_y, int right_racket_y, int dx) {
    if (ball_x == RIGHT_RACKET_X - 1 && ball_y >= right_racket_y - 1 && ball_y <= right_racket_y + 1) {
        dx = -dx;
    }
    return dx;
}

int IsGoalLeft(int ball_x) { return ball_x <= 0; }

int IsGoalRight(int ball_x) { return ball_x >= WIDTH - 1; }

int ResetBallX(void) { return WIDTH / 2; }

int ResetBallY(void) { return HEIGHT / 2; }

int HasWinner(int left_score, int right_score) { return left_score >= WIN_SCORE || right_score >= WIN_SCORE; }

char GetCellSymbol(int x, int y, int ball_x, int ball_y, int left_racket_y, int right_racket_y) {
    if (x == ball_x && y == ball_y) {
        return BALL_SYMBOL;
    }

    if (x == LEFT_RACKET_X && y >= left_racket_y - 1 && y <= left_racket_y + 1) {
        return RACKET_SYMBOL;
    }

    if (x == RIGHT_RACKET_X && y >= right_racket_y - 1 && y <= right_racket_y + 1) {
        return RACKET_SYMBOL;
    }

    if (y == 0 || y == HEIGHT - 1) {
        return WALL_HORIZONTAL_SYMBOL;
    }

    if (x == 0 || x == WIDTH - 1) {
        return WALL_VERTICAL_SYMBOL;
    }

    if (x == ((WIDTH - 2) / 2)) {
        return WALL_VERTICAL_SYMBOL;
    }

    return EMPTY_SYMBOL;
}

void DrawField(int ball_x, int ball_y, int left_racket_y, int right_racket_y, int left_score,
               int right_score) {
    printw("%c", NEW_LINE);
    printw("Score: %d : %d\n", left_score, right_score);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            addch(GetCellSymbol(x, y, ball_x, ball_y, left_racket_y, right_racket_y));
        }
        addch(NEW_LINE);
    }
    napms(CADR_DELAY);
}

char ReadAction(void) {
    char res;
    if ((res = getch()) != ERR) {
        return res;
    }
    return '\0';
}
