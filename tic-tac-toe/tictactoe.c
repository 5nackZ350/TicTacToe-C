/*
 * Tic-Tac-Toe
 *
 * Play against a friend (2 players) or against the computer.
 * The computer plays: win if possible -> block -> centre -> corner -> side.
 *
 * Build:  gcc -Wall -Wextra -std=c11 -o tictactoe tictactoe.c
 * Run:    ./tictactoe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 3

static const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},   /* rows    */
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},   /* columns */
    {0, 4, 8}, {2, 4, 6}               /* diagonals */
};

static void print_board(const char b[9]) {
    printf("\n");
    for (int r = 0; r < SIZE; r++) {
        printf(" %c | %c | %c \n", b[r * 3], b[r * 3 + 1], b[r * 3 + 2]);
        if (r < SIZE - 1) printf("---+---+---\n");
    }
    printf("\n");
}

static void reset_board(char b[9]) {
    for (int i = 0; i < 9; i++) b[i] = '1' + i;   /* show cell numbers */
}

static int is_free(const char b[9], int i) {
    return b[i] != 'X' && b[i] != 'O';
}

/* Returns 'X' or 'O' if that player has won, 'D' for draw, 0 if ongoing. */
static char check_winner(const char b[9]) {
    for (int i = 0; i < 8; i++) {
        const int *l = LINES[i];
        if (b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) return b[l[0]];
    }
    for (int i = 0; i < 9; i++)
        if (is_free(b, i)) return 0;
    return 'D';
}

/* Find a cell where `player` would complete a line, or -1. */
static int winning_move(char b[9], char player) {
    for (int i = 0; i < 9; i++) {
        if (!is_free(b, i)) continue;
        char saved = b[i];
        b[i] = player;
        char w = check_winner(b);
        b[i] = saved;
        if (w == player) return i;
    }
    return -1;
}

static int computer_move(char b[9], char me) {
    char opp = (me == 'X') ? 'O' : 'X';
    int m;
    if ((m = winning_move(b, me))  >= 0) return m;
    if ((m = winning_move(b, opp)) >= 0) return m;
    if (is_free(b, 4)) return 4;

    static const int corners[4] = {0, 2, 6, 8};
    static const int sides[4]   = {1, 3, 5, 7};
    int options[4], n = 0;

    for (int i = 0; i < 4; i++) if (is_free(b, corners[i])) options[n++] = corners[i];
    if (n > 0) return options[rand() % n];

    for (int i = 0; i < 4; i++) if (is_free(b, sides[i])) options[n++] = sides[i];
    return options[rand() % n];
}

static int read_move(const char b[9], char player) {
    char line[32];
    for (;;) {
        printf("Player %c, choose a cell (1-9): ", player);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        char *end;
        long v = strtol(line, &end, 10);
        if (end == line || (*end != '\n' && *end != '\0') || v < 1 || v > 9) {
            printf("  Enter a number from 1 to 9.\n");
            continue;
        }
        if (!is_free(b, (int)v - 1)) {
            printf("  That cell is taken.\n");
            continue;
        }
        return (int)v - 1;
    }
}

static int ask_yes_no(const char *prompt) {
    char line[32];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) return 0;
        if (line[0] == 'y' || line[0] == 'Y') return 1;
        if (line[0] == 'n' || line[0] == 'N') return 0;
        printf("  Please answer y or n.\n");
    }
}

static int ask_mode(void) {
    char line[32];
    for (;;) {
        printf("1) Two players\n2) Play vs computer\nChoose: ");
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (line[0] == '1' || line[0] == '2') return line[0] - '0';
        printf("  Enter 1 or 2.\n");
    }
}

/* Plays one game. Returns 'X', 'O' or 'D'. */
static char play_game(int vs_computer) {
    char board[9];
    char current = 'X';
    reset_board(board);

    for (;;) {
        print_board(board);
        int move;
        if (vs_computer && current == 'O') {
            move = computer_move(board, 'O');
            printf("Computer plays %d.\n", move + 1);
        } else {
            move = read_move(board, current);
        }
        board[move] = current;

        char w = check_winner(board);
        if (w) {
            print_board(board);
            return w;
        }
        current = (current == 'X') ? 'O' : 'X';
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    printf("=== Tic-Tac-Toe ===\n");
    int vs_computer = (ask_mode() == 2);
    if (vs_computer) printf("You are X. The computer is O.\n");

    int x_wins = 0, o_wins = 0, draws = 0;
    do {
        char result = play_game(vs_computer);
        if (result == 'D') { printf("It's a draw!\n"); draws++; }
        else {
            if (vs_computer && result == 'O') printf("The computer wins!\n");
            else printf("Player %c wins!\n", result);
            if (result == 'X') x_wins++; else o_wins++;
        }
        printf("Score - X: %d  O: %d  Draws: %d\n", x_wins, o_wins, draws);
    } while (ask_yes_no("Play again? (y/n): "));

    printf("Thanks for playing!\n");
    return 0;
}
