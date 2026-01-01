#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  20
#define HEIGHT 10
#define MAX_LEN 100

typedef struct {
    int x, y;
} Point;

void clear_screen() {
    // ANSI escape: clear and move cursor to top-left
    printf("\033[2J\033[H");
}

void draw_board(Point snake[], int len, Point food, int score) {
    clear_screen();
    printf("Simple Snake (W/A/S/D + Enter, Q to quit)\n");
    printf("Score: %d\n\n", score);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char ch = ' ';
            // snake head
            if (x == snake[0].x && y == snake[0].y) {
                ch = 'O';
            } else if (x == food.x && y == food.y) {
                ch = '*';
            } else {
                for (int i = 1; i < len; i++) {
                    if (x == snake[i].x && y == snake[i].y) {
                        ch = 'o';
                        break;
                    }
                }
            }
            // border
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                ch = '#';
            }
            putchar(ch);
        }
        putchar('\n');
    }
}

int positions_equal(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

int main(void) {
    Point snake[MAX_LEN];
    int length = 3;
    Point food;
    int dx = 1, dy = 0;   // initial direction: right
    int score = 0;
    char input[32];

    srand((unsigned int)time(NULL));

    // initial snake in the middle
    snake[0].x = WIDTH / 2;
    snake[0].y = HEIGHT / 2;
    snake[1].x = snake[0].x - 1;
    snake[1].y = snake[0].y;
    snake[2].x = snake[0].x - 2;
    snake[2].y = snake[0].y;

    // place first food
    while (1) {
        food.x = rand() % (WIDTH - 2) + 1;
        food.y = rand() % (HEIGHT - 2) + 1;
        int on_snake = 0;
        for (int i = 0; i < length; i++) {
            if (positions_equal(food, snake[i])) {
                on_snake = 1;
                break;
            }
        }
        if (!on_snake) break;
    }

    while (1) {
        draw_board(snake, length, food, score);

        printf("\nMove (W/A/S/D, Q to quit): ");
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }

        char c = input[0];
        if (c == 'q' || c == 'Q') {
            break;
        } else if (c == 'w' || c == 'W') {
            dx = 0; dy = -1;
        } else if (c == 's' || c == 'S') {
            dx = 0; dy = 1;
        } else if (c == 'a' || c == 'A') {
            dx = -1; dy = 0;
        } else if (c == 'd' || c == 'D') {
            dx = 1; dy = 0;
        }

        // move body
        for (int i = length - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }
        // move head
        snake[0].x += dx;
        snake[0].y += dy;

        // collision with wall
        if (snake[0].x <= 0 || snake[0].x >= WIDTH - 1 ||
            snake[0].y <= 0 || snake[0].y >= HEIGHT - 1) {
            clear_screen();
            printf("Game Over! You hit the wall.\nFinal score: %d\n", score);
            break;
        }

        // collision with self
        for (int i = 1; i < length; i++) {
            if (positions_equal(snake[0], snake[i])) {
                clear_screen();
                printf("Game Over! You hit yourself.\nFinal score: %d\n", score);
                return 0;
            }
        }

        // eat food
        if (positions_equal(snake[0], food)) {
            if (length < MAX_LEN) {
                snake[length] = snake[length - 1];
                length++;
            }
            score += 10;

            // new food
            while (1) {
                food.x = rand() % (WIDTH - 2) + 1;
                food.y = rand() % (HEIGHT - 2) + 1;
                int on_snake = 0;
                for (int i = 0; i < length; i++) {
                    if (positions_equal(food, snake[i])) {
                        on_snake = 1;
                        break;
                    }
                }
                if (!on_snake) break;
            }
        }
    }

    return 0;
}
