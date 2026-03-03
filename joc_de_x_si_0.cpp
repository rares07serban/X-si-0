#include <iostream>
using namespace std;

char board[3][3] = { {'1', '2', '3'},
                     {'4', '5', '6'},
                     {'7', '8', '9'} };
char current_marker;
int current_player;

void drawBoard() {
    cout << "\n Tabla de joc: \n\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << " \n\n";
}

bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return true;
    } else {
        return false;
    }
}

int checkWinner() {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return current_player;
    for (int i = 0; i < 3; i++)
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return current_player;
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return current_player;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return current_player;

    return 0;
}

void swapPlayerAndMarker() {
    if (current_marker == 'X') current_marker = 'O';
    else current_marker = 'X';

    if (current_player == 1) current_player = 2;
    else current_player = 1;
}

int main() {
    cout << "--- GAME START >:) ---\n";
    current_player = 1;
    current_marker = 'X';
    drawBoard();

    int player_won;
    int turn;

    for (turn = 0; turn < 9; turn++) {
        cout << "Jucatorul " << current_player << " (" << current_marker << "), alege un numar (1-9): ";
        int slot;
        cin >> slot;

        if (slot < 1 || slot > 9) {
            cout << "Alegere invalida! Alege un numar de la 1 la 9.\n";
            turn--; // Nu contorizăm mutarea greșită
            continue;
        }
        if (!placeMarker(slot)) {
            cout << "Locul este deja ocupat! Incearca din nou.\n";
            turn--;
            continue;
        }
        drawBoard();
        player_won = checkWinner();
        if (player_won != 0) {
            cout << ">>> Felicitari! Jucatorul " << player_won << " a castigat! <<<\n";
            break;
        }

        swapPlayerAndMarker();
    }
    if (turn == 9 && player_won == 0) {
        cout << "Meciul s-a incheiat la egalitate!\n";
    }

    return 0;
}
