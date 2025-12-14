#include <windows.h>

#define SIZE 9

HWND cells[SIZE][SIZE];
int grid[SIZE][SIZE];

bool isSafe(int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;

    return true;
}

bool solveSudoku() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isSafe(row, col, num)) {
                        grid[row][col] = num;
                        if (solveSudoku())
                            return true;
                        grid[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void ReadGrid() {
    char buf[2];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            GetWindowTextA(cells[i][j], buf, 2);
            grid[i][j] = (buf[0] >= '1' && buf[0] <= '9') ? buf[0] - '0' : 0;
        }
    }
}

void DisplayGrid() {
    char buf[2];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            buf[0] = grid[i][j] + '0';
            buf[1] = '\0';
            SetWindowTextA(cells[i][j], buf);
        }
    }
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {

    case WM_COMMAND:
        if (wp == 1) {
            ReadGrid();
            if (solveSudoku())
                DisplayGrid();
            else
                MessageBox(hwnd, "No solution exists!", "Error", MB_OK);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInst;
    wc.lpszClassName = "SudokuWindow";
    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
        "SudokuWindow", "Sudoku Solver",
        WS_OVERLAPPEDWINDOW,
        200, 100, 420, 500,
        NULL, NULL, hInst, NULL
    );

    int x = 30, y = 30;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cells[i][j] = CreateWindow(
                "EDIT", "",
                WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER,
                x + j * 35, y + i * 35, 30, 30,
                hwnd, NULL, hInst, NULL
            );
        }
    }

    CreateWindow(
        "BUTTON", "Solve Sudoku",
        WS_VISIBLE | WS_CHILD,
        140, 370, 120, 35,
        hwnd, (HMENU)1, hInst, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}