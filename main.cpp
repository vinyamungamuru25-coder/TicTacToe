#include <iostream>
#include <array>
using namespace std;

// ─── Board ───────────────────────────────────────────────────────────────────
// A 1-D array of 9 chars represents the 3×3 grid.
// Positions are numbered 1–9 (shown to the player).
// Index mapping:  position - 1  →  board[0..8]
array<char, 9> board;

// Fill every cell with its position number (as a char)
void resetBoard() {
    for (int i = 0; i < 9; i++)
        board[i] = '1' + i;   // '1'..'9'
}

// Print the board with borders
void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        cout << " " << board[i] << " ";
        if (i % 3 != 2)      cout << "|";   // vertical divider
        else if (i < 8)      cout << "\n---+---+---\n"; // horizontal divider
    }
    cout << "\n\n";
}

// ─── Game Logic ──────────────────────────────────────────────────────────────
// All eight winning lines (stored as index triples)
const int WIN_LINES[8][3] = {
    {0,1,2}, {3,4,5}, {6,7,8},   // rows
    {0,3,6}, {1,4,7}, {2,5,8},   // columns
    {0,4,8}, {2,4,6}             // diagonals
};

// Returns 'X', 'O', 'D' (draw), or '\0' (game still going)
char checkResult() {
    // Win check
    for (auto& line : WIN_LINES) {
        if (board[line[0]] == board[line[1]] &&
            board[line[1]] == board[line[2]])
            return board[line[0]];  // 'X' or 'O'
    }
    // Draw check – no digit left means all cells filled
    for (char c : board)
        if (c >= '1' && c <= '9') return '\0';   // still moves left
    return 'D';
}

// Ask the current player for a valid move and apply it
void makeMove(char player) {
    int pos;
    while (true) {
        cout << "Player " << player << ", enter position (1-9): ";
        cin  >> pos;

        if (pos < 1 || pos > 9) {
            cout << "  ✗  Out of range. Try again.\n";
            continue;
        }
        if (board[pos - 1] == 'X' || board[pos - 1] == 'O') {
            cout << "  ✗  Already taken. Try again.\n";
            continue;
        }
        board[pos - 1] = player;
        break;
    }
}

// ─── Main ────────────────────────────────────────────────────────────────────
int main() {
    cout << "=============================\n";
    cout << "       TIC  TAC  TOE\n";
    cout << "=============================\n";
    cout << "  How to play: enter the\n";
    cout << "  position number shown on\n";
    cout << "  the board (1–9).\n";
    cout << "=============================\n";

    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard();
        displayBoard();

        char currentPlayer = 'X';
        char result = '\0';

        // ── Game loop ──────────────────────────────────────────────────────
        while (result == '\0') {
            makeMove(currentPlayer);
            displayBoard();

            result = checkResult();

            // Toggle player
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }

        // ── Outcome ────────────────────────────────────────────────────────
        if (result == 'D')
            cout << "  It's a DRAW!\n\n";
        else
            cout << "  Player " << result << " WINS! 🎉\n\n";

        cout << "Play again? (y/n): ";
        cin  >> playAgain;
        cout << "\n";
    }

    cout << "Thanks for playing!\n";
    return 0;
}