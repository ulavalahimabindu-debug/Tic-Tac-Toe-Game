
#include <iostream>
using namespace std;

char board[3][3];

void initializeBoard() {
    char value = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = value++;
        }
    }
}

void displayBoard() {
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << "\n";

        if (i < 2)
            cout << "---+---+---\n";
    }

    cout << "\n";
}

bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

bool isDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

int main() {
    char playAgain;

    do {
        initializeBoard();

        char currentPlayer = 'X';
        int position;
        bool gameOver = false;

        cout << "\n===== TIC TAC TOE GAME =====\n";

        while (!gameOver) {
            displayBoard();

            cout << "Player " << currentPlayer;
            cout << ", enter position (1-9): ";
            cin >> position;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input! Enter a number.\n";
                continue;
            }

            if (position < 1 || position > 9) {
                cout << "Invalid position! Try again.\n";
                continue;
            }

            int row = (position - 1) / 3;
            int col = (position - 1) % 3;

            if (board[row][col] == 'X' ||
                board[row][col] == 'O') {
                cout << "Position already taken!\n";
                continue;
            }

            board[row][col] = currentPlayer;

            if (checkWin(currentPlayer)) {
                displayBoard();
                cout << "Player " << currentPlayer;
                cout << " wins!\n";
                gameOver = true;
            }
            else if (isDraw()) {
                displayBoard();
                cout << "Game Draw!\n";
                gameOver = true;
            }
            else {
                currentPlayer =
                    (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nPlay Again? (Y/N): ";
        cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');

    cout << "\nThank you for playing!\n";

    return 0;
}
