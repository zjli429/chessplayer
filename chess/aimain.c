#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


int directions[8][2] = {
    {1, 0}, {-1, 0},   // vertical 
    {0, 1}, {0, -1},   // horizontal
    {1, 1}, {-1, -1},
    {1, -1}, {-1, 1}   // diagonal 
};

int aiplyr = 0;

int initial(int board[]) {
    for (int i = 0; i <= 88; i++) {
        if (i < 11 || i % 10 == 9 || i % 10 == 0)
            board[i] = -1;
        else if (i <= 13 || i == 21 || i == 22 || i == 31)
            board[i] = 1;
        else if (i == 68 || i == 78 || i == 77 || i >= 86)
            board[i] = 2;
        else
            board[i] = 0;
    }
    return 0;
}

int scorecnt(int start, int end, int player) {
    int x, y;
    if (player == 1) {
        x = end % 10 - start % 10;
        y = end / 10 - start / 10;
    }
    else {
        x = start % 10 - end % 10;
        y = start / 10 - end / 10;
    }
    return abs(x) * x + abs(y) * y;
}

int printb(const int* board) {
    printf("  1 2 3 4 5 6 7 8\n");
    for (int i = 1; i <= 8; i++) {
        printf("%d ", i);
        for (int j = 1; j <= 8; j++) {
            if (board[i * 10 + j] == 1)
                printf("# ");
            else if (board[i * 10 + j] == 2)
                printf("O ");
            else
                printf(". ");
        }
        printf("\n");
    }
    return 0;
}

int findmove(int board[], int moveBoard[], int start, int stp) {
    int row = start / 10, col = start % 10;
    for (int d = 0; d < 8; d++) {
        int rowd = directions[d][0];
        int cold = directions[d][1];
        int flg = 0;
        for (int i = 1; i <= 8; i++) {
            int step = start + rowd * 10 * i + cold * i;
            if (step < 0 || step>88 || board[step] == -1) {
                break;
            }
            if (i == 1 && board[step] == 0 && stp == 0) {
                moveBoard[step] = 2;
            }
            if (board[step] == 2 || board[step] == 1) {
                if (flg == 0)
                    flg = i;
                else
                    break;
            }
            if (i == flg * 2 && board[step] == 0) {
                if (moveBoard[step] == 1)
                    break;
                moveBoard[step] = 1;
                findmove(board, moveBoard, step, stp + 1);
                break;
            }
        }
    }

    return 0;
}

int validmove(int board[], int start, int end, int player) {
    //important!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    board[start] = 0;
    int moveBoard[89];
    for (int i = 0; i < 89; i++) {
        moveBoard[i] = 0;
    }
    findmove(board, moveBoard, start, 0);//find all the possible places
    if (moveBoard[end] == 0)//check if is possible
    {
        board[start] = player;
        return 1;
    }
    board[end] = player;
    return 0;
}

int check(int board[], char input[], int player) {
    int c = 0, start, end;
    if (strlen(input) != 4)
        c = 1;
    for (int i = 0; i < 4; i++) {
        if (!isdigit(input[i])) {
            c = 1;
            break;
        }
    }
    start = (input[0] - '0') * 10 + input[1] - '0';
    end = (input[2] - '0') * 10 + input[3] - '0';
    if (c == 1) {
        printf("Invalid input format, please input again:\n");
        return c;
    }
    if (board[start] == -1 || board[end] == -1) {
        printf("Input out of the game board, please input again:\n");
        return -1;
    }
    if (board[start] != player)
    {
        printf("Invalid starting location, please input again:\n");
        return -1;
    }
    if (board[end] != 0)
    {
        printf("Invalid ending location, please input again:\n");
        return -1;
    }
    if (validmove(board, start, end, player) == 1) {
        printf("The move violates the game rule, please input again:\n");
        return -1;
    }
    return 0;
}

int ai_player(int player, const int* board) {
    int beststep = 0, score = -99;
    for (int i = 1; i <= 8; i++) {
        for (int j = 1; j <= 8; j++) {
            int start = i * 10 + j;
            if (board[start] == player) {
                int moveBoard[89], boardrep[89];
                for (int i = 0; i < 89; i++) {
                    moveBoard[i] = 0;
                    boardrep[i] = board[i];
                }
                boardrep[start] = 0;
                findmove(boardrep, moveBoard, start, 0);
                moveBoard[start] = 0;
                for (int m = 1; m <= 8; m++) {
                    for (int k = 1; k <= 8; k++) {
                        if (moveBoard[m * 10 + k] != 0 && scorecnt(start, m * 10 + k, player) > score) {
                            score = scorecnt(start, m * 10 + k, player);
                            beststep = start * 100 + m * 10 + k;
                        }
                    }
                }
            }
        }
    }
    return beststep;
}

int win(int board[]) {
    int flag = 1;
    for (int i = 68; i <= 88; i++) {
        if (i == 68 || i == 78 || i == 77 || i >= 86) {
            flag = flag * board[i];
        }
    }
    if (flag >= 1 && flag < 64)
        return 1;
    flag = 1;
    for (int i = 11; i <= 31; i++) {
        if (i <= 13 || i == 21 || i == 22 || i == 31) {
            flag = flag * board[i];
        }
    }
    if (flag > 1 && flag <= 64)
        return 2;
    return 0;
}

int move(int board[], int player, int step) {
    printb(board);
    if (player == 1)
        printf("Blue(#)'s turn:\n");
    else
        printf("Red(O)'s turn:\n");
    if (player != aiplyr) {
        char input[100];
        do
        {
            scanf("%s", input);
        } while (check(board, input, player) != 0);
    }
    else {
        int aimove = ai_player(player, board);
        board[aimove / 100] = 0;
        board[aimove % 100] = player;
    }
    if (win(board) == 1) {
        printb(board);
        printf("Blue(#) wins! ");
        return 0;
    }
    else if (win(board) == 2) {
        printb(board);
        printf("Red(O) wins! ");
        return 0;
    }
    step++;
    if (step == 200) {
        printf("It's a draw! ");
        return 0;
    }
    player = 3 - player;
    move(board, player, step);
    return 0;
}

int main() {
    int board[89], mode;
    initial(board);
    printf("Mode: ");
    scanf("%d", &mode);
    if (mode == 2) {
        printf("Computer play first(enter 1) or human play first(enter 2)?\n");
        char input;
        do {
            scanf("%c", &input);
        } while (input != '1' && input != '2');
        aiplyr = input - '0';
    }
    move(board, 1, 0);
    return 0;
}