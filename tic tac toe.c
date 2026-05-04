#include <stdio.h>
#include <stdlib.h>

char board[3][3];

// Initialize board with numbers 1–9
void initBoard() {
    char ch = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

// Display the board
void displayBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i < 2)
            printf("\n---|---|---\n");
    }
    printf("\n\n");
}

// Check if move is valid
int isValidMove(int pos) {
    if (pos < 1 || pos > 9)
        return 0;

    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O')
        return 0;

    return 1;
}

// Place move on board
void makeMove(int pos, char player) {
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;
    board[row][col] = player;
}

// Check winner
int checkWinner() {
    // Rows and Columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return 1;
    }

    // Diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}

// Main game logic
void playGame() {
    int pos, moves = 0;
    char currentPlayer = 'X';

    initBoard();

    while (moves < 9) {
        displayBoard();
        printf("Player %c, enter position (1-9): ", currentPlayer);

        // Input validation
        if (scanf("%d", &pos) != 1) {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n'); // clear input buffer
            continue;
        }

        if (!isValidMove(pos)) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        makeMove(pos, currentPlayer);
        moves++;

        if (checkWinner()) {
            displayBoard();
            printf("🎉 Player %c wins!\n", currentPlayer);
            return;
        }

        // Switch player
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    displayBoard();
    printf("It's a draw!\n");
}

int main() {
    char choice;

    do {
        playGame();

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}
