#include <iostream>
#include <sstream>
#include <string>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;
    int moves;

    void displayBoard() const {
        const string block = "\xE2\x96\x88";
        const string wall = block + block;

        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            cout << "     " << wall << "     " << wall << '\n';
            cout << "  " << board[row * 3]
                 << "  " << wall << "  " << board[row * 3 + 1]
                 << "  " << wall << "  " << board[row * 3 + 2] << '\n';
            cout << "     " << wall << "     " << wall << '\n';

            if (row < 2) {
                for (int i = 0; i < 19; ++i) {
                    cout << block;
                }
                cout << '\n';
            }
        }
        cout << '\n';
    }

    bool makeMove(int position) {
        if (position < 1 || position > 9) {
            return false;
        }

        int index = position - 1;
        if (board[index] == 'X' || board[index] == 'O') {
            return false;
        }

        board[index] = (currentPlayer == 1) ? 'X' : 'O';
        ++moves;
        return true;
    }

    bool checkWin() const {
        const int lines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
            {0, 4, 8}, {2, 4, 6}
        };

        for (int i = 0; i < 8; ++i) {
            char first = board[lines[i][0]];
            if (first == board[lines[i][1]] &&
                first == board[lines[i][2]]) {
                return true;
            }
        }
        return false;
    }

public:
    TicTacToe() : currentPlayer(1), moves(0) {
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }
    }

    void play() {
        displayBoard();

        while (true) {
            cout << "Player " << currentPlayer
                 << ", 請輸入『1~9』的數字: ";
                 
            string input;
            if (!getline(cin, input)) {
                return;
            }

            istringstream parser(input);
            int position;
            char extra;

            if (!(parser >> position) || (parser >> extra) ||
                !makeMove(position)) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            displayBoard();


            if (checkWin()) {
                cout << "==>Player " << currentPlayer << " win\n";
                break;
            }

            if (moves == 9) {
                cout << "==>Game draw\n";
                break;
            }

            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
