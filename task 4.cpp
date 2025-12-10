#include <iostream>
using namespace std;

const int N = 9;

// Function to print the Sudoku grid
void PrintGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            cout << grid[row][col] << " ";
        }
        cout << endl;
    }
}

// Function to check if placing num at grid[row][col] is valid
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check row
    for (int x = 0; x < N; x++)
        if (grid[row][x] == num) return false;

    // Check column
    for (int x = 0; x < N; x++)
        if (grid[x][col] == num) return false;

    // Check 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num) return false;

    return true;
}

// Backtracking function to solve the Sudoku
bool SolveSudoku(int grid[N][N]) {
    int row, col;
    bool emptyFound = false;

    // Find an empty cell
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                emptyFound = true;
                break;
            }
        }
        if (emptyFound) 
        break;
    }

    // If no empty cell, puzzle is solved
    if (!emptyFound) {
        return true;
    }

    // Try digits 1-9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            
            if (SolveSudoku(grid)) return true;

             // Backtracking -> undo the change.
            grid[row][col] = 0;
        }
    }

    return false;
}

int main() {
    int grid[N][N] = {
    {0, 2, 0, 6, 0, 8, 0, 0, 0},
    {5, 8, 0, 0, 0, 9, 7, 0, 0},
    {0, 0, 0, 0, 4, 0, 0, 0, 0},
    {3, 7, 0, 0, 0, 0, 5, 0, 0},
    {6, 0, 0, 0, 0, 0, 0, 0, 4},
    {0, 0, 8, 0, 0, 0, 0, 1, 3},
    {0, 0, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 9, 8, 0, 0, 0, 3, 6},
    {0, 0, 0, 3, 0, 6, 0, 9, 0}
    };

    if (SolveSudoku(grid)) {
        cout << "Sudoku solved successfully:\n";
        PrintGrid(grid);
    }
    else {
        cout << "No solution exists.\n";
    }

    return 0;
}
