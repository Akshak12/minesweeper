#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Constants for grid
const int TILE_SIZE = 32;  // Not used now (kept for reference)
const int ROWS = 10;
const int COLS = 10;
const int TOTAL_MINES = 15;

// Game data arrays
int mineField[ROWS][COLS];       // -1 = mine, 0–8 = adjacent mine count
int tileState[ROWS][COLS];       // 0 = hidden, 1 = revealed, 2 = flagged

// Initialize the game board
void setupGame() {
    // Reset the minefield and tile states
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            mineField[row][col] = 0;
            tileState[row][col] = 0;
        }
    }

    // Randomly place mines
    int placedMines = 0;
    while (placedMines < TOTAL_MINES) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (mineField[row][col] == -1) continue; // Already a mine

        mineField[row][col] = -1;
        placedMines++;

        // Update surrounding cells
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int newRow = row + dx;
                int newCol = col + dy;

                if (newRow >= 0 && newRow < ROWS &&
                    newCol >= 0 && newCol < COLS &&
                    mineField[newRow][newCol] != -1) {
                    mineField[newRow][newCol]++;
                }
            }
        }
    }
}

// Recursively reveal empty tiles
void revealTile(int row, int col) {
    if (row < 0 || col < 0 || row >= ROWS || col >= COLS) return;
    if (tileState[row][col] != 0) return; // Already revealed or flagged

    tileState[row][col] = 1; // Reveal the tile

    if (mineField[row][col] == 0) {
        // If no nearby mines, reveal neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                revealTile(row + dx, col + dy);
            }
        }
    }
}

// Display the current board in console
void displayBoard(bool revealAll = false) {
    cout << "\n   ";
    for (int col = 0; col < COLS; col++) cout << col << " ";
    cout << "\n";

    for (int row = 0; row < ROWS; row++) {
        cout << row << "  ";
        for (int col = 0; col < COLS; col++) {
            if (revealAll || tileState[row][col] == 1) {
                if (mineField[row][col] == -1)
                    cout << "* ";
                else
                    cout << mineField[row][col] << " ";
            } else if (tileState[row][col] == 2) {
                cout << "F ";
            } else {
                cout << "# ";
            }
        }
        cout << "\n";
    }
}

// Check for win condition
bool checkWin() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (mineField[row][col] != -1 && tileState[row][col] == 0)
                return false;
        }
    }
    return true;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    setupGame();

    bool gameOver = false;
    while (!gameOver) {
        displayBoard();

        int r, c;
        char action;
        cout << "\nEnter action (r = reveal, f = flag): ";
        cin >> action;
        cout << "Enter row and column: ";
        cin >> r >> c;

        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
            cout << "Invalid position!\n";
            continue;
        }

        if (action == 'r') {
            if (mineField[r][c] == -1) {
                cout << "\nBOOM! You hit a mine. Game over.\n";
                displayBoard(true);
                gameOver = true;
            } else {
                revealTile(r, c);
                if (checkWin()) {
                    cout << "\n🎉 Congratulations! You cleared the board!\n";
                    displayBoard(true);
                    gameOver = true;
                }
            }
        } else if (action == 'f') {
            if (tileState[r][c] == 0)
                tileState[r][c] = 2;
            else if (tileState[r][c] == 2)
                tileState[r][c] = 0;
        } else {
            cout << "Invalid action!\n";
        }
    }

    return 0;
}
