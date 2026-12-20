// Circuit Cascade - Phase 2 (all logic in main)
// Student: Arham, roll number 26F-0707, section BCS-1E

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// Starter data: constants and tables (do not change).

const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;

const int STRAIGHT = 0;
const int CORNER   = 1;
const int TEE      = 2;
const int CROSS    = 3;
const int SOURCE   = 4;
const int BATTERY  = 5;
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

const bool BASE_OPEN[TILE_TYPES][DIRS] = {
    { true,  false, true,  false },
    { true,  true,  false, false },
    { true,  true,  true,  false },
    { true,  true,  true,  true  },
    { true,  true,  true,  true  },
    { true,  true,  true,  true  }
};

const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

const int MAX_STAGES      = 10;
const int MAX_MULTIPLIER  = 3;
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY  = 100;
const int BONUS_PER_MOVE  = 10;
const int START_TRIES     = 500;

const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS]  = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS]  = { 3, 3, 2 };
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
    { "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
    { "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
    { "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};

const int MAX_SCORES = 5;
const int NAME_SIZE  = 21;

const int LINE_SIZE  = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
    {
        "I0I2I2L1T0T1L3X2",
        "T3L2I0L3L3L1T1L1",
        "I1L1I2T1L3X2T2L3",
        "S0I1I1I0I1I1I1B0",
        "L1L1T2X3L2X3L1L2",
        "T0L0I0I0L1T0X1L1",
        "I0L0I2L1L0I0I0I0",
        "L2I1X1T0L0L1I0L0" },
    {
        "I0I2I2L1T0T1L3X2",
        "T3L2I0L3L3L1T1L1",
        "I1L1I2I1L3X2T2L3",
        "S0I1I1I0I1I1I1B0",
        "L1L1T2X3L2X3L1L2",
        "T0L0I0I0L1T0X1L1",
        "I0L0I2L1L0I0I0I0",
        "L2I1X1T0L0L1I0L0" },
    {
        "L3T3L3L3I1L3B0L1",
        "I3X3T1X3L1I2I0X3",
        "I3X3L0I1L3I1I0L3",
        "S0I1I1I0I1I1T2T3",
        "I3T1T3L0L1T2I0X1",
        "I1L0T3L2T0I1I0I0",
        "I1L2L1T0I2I3I0X1",
        "T1T1I0T3L2I0B0L1" },
    {
        "T0L3T0I3L2T1I3B0",
        "L2I3I2L3L2L1T2T2",
        "I3X1L3I0L1I2T2X1",
        "L3L3I2L1I3L0I3L0",
        "S0I1L1T1I0L1I2L3",
        "L1T2I0I2L2I1X1L2",
        "L3I1L3L2L0L3L1L3",
        "T1X2T3T3I1L3L1L2" }
};

// Colour codes for the terminal (optional)
const int C_RESET = 0, C_YELLOW = 1, C_RED = 2, C_WHITE = 3, C_GREY = 4,
          C_PURPLE = 5, C_BLUE = 6, C_GREEN = 7;
const bool USE_COLOUR = true;

// Start the game.
int main() {

    // Text buffers and the player's name
    char inputLine[LINE_SIZE];
    char words[MAX_TOKENS][TOKEN_SIZE];
    int numberValue[MAX_TOKENS];
    bool numberIsValid[MAX_TOKENS];
    char playerName[NAME_SIZE];

    // Board data: tiles, turns and the power map
    int tileType[ROWS][COLS];
    int tileRotation[ROWS][COLS];
    bool isPowered[ROWS][COLS];
    int copyType[ROWS][COLS];
    int copyRotation[ROWS][COLS];
    bool copyPowered[ROWS][COLS];
    int queueRow[CELLS];
    int queueCol[CELLS];
    int poweredTiles = 0;
    int poweredBatteries = 0;
    int copyTiles = 0;
    int copyBatteries = 0;

    // High-score table (kept in memory in this version)
    int highCount = 0;
    char highNames[MAX_SCORES][NAME_SIZE];
    int highScores[MAX_SCORES];
    int highLevels[MAX_SCORES];

    srand((unsigned)time(0));
    int sysResult = system("");
    (void)sysResult;

    char COL_CODE[8][12] = {
        "\033[0;97m", "\033[1;93m", "\033[1;91m", "\033[97m",
        "\033[90m", "\033[95m", "\033[94m", "\033[92m"
    };
    if (!USE_COLOUR) {
        for (int i = 0; i < 8; i++) COL_CODE[i][0] = '\0';
    }

    cout << COL_CODE[C_YELLOW] << "============================================================================\n";
    cout << "                             CIRCUIT CASCADE\n";
    cout << "============================================================================\n";
    cout << COL_CODE[C_WHITE];

    // Ask for the player's name
    bool nameOk = false;
    while (!nameOk) {
        cout << "Enter your name: ";
        if (!cin.getline(inputLine, LINE_SIZE)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(100000, '\n');
            cout << "That line is too long. Please type a shorter one.\n";
            continue;
        }

        int start = 0;
        while (inputLine[start] == ' ') start++;
        int end = (int)strlen(inputLine);
        while (end > start && inputLine[end - 1] == ' ') end--;
        int len = end - start;

        bool ok = (len >= 1 && len <= 20);
        int letters = 0;
        for (int i = start; i < end && ok; i++) {
            char character = inputLine[i];
            bool isLetter = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z');
            bool isDigit = (character >= '0' && character <= '9');
            if (isLetter) letters++;
            else if (!isDigit && character != ' ') ok = false;
        }
        if (ok && letters >= 1) {
            for (int i = 0; i < len; i++) playerName[i] = inputLine[start + i];
            playerName[len] = '\0';
            nameOk = true;
        } else {
            cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
        }
    }
    cout << "Welcome, " << playerName << "!\n";

    // Main menu: keep showing menus until the player exits
    int menuScreen = 0;
    while (true) {

        if (menuScreen == 0) {
            cout << "\n=== MAIN MENU ===\n";
            cout << " 1  Play a level\n 2  How to play\n 3  High scores\n 0  Exit\n";
        } else {
            cout << "\n=== LEVEL MENU ===\n";
            for (int i = 0; i < LEVELS; i++) {
                cout << " " << (i + 1) << "  " << LEVEL_NAME[i] << "  ("
                     << LEVEL_MOVES[i] << " moves, target " << LEVEL_TARGET[i]
                     << ", " << LEVEL_HINTS[i] << " hints)\n";
            }
            cout << " 0  Back\n";
        }
        cout << "Choose a number: ";
        if (!cin.getline(inputLine, LINE_SIZE)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(100000, '\n');
            cout << "That line is too long. Please type a shorter one.\n";
            continue;
        }

        int menuWordCount = 0;
        int menuPos = 0;
        while (inputLine[menuPos] != '\0') {
            while (inputLine[menuPos] == ' ') menuPos++;
            if (inputLine[menuPos] == '\0') break;
            if (menuWordCount < MAX_TOKENS) {
                int charPos = 0;
                while (inputLine[menuPos] != '\0' && inputLine[menuPos] != ' ') {
                    char character = inputLine[menuPos];
                    if (character >= 'a' && character <= 'z') character = (char)(character - 'a' + 'A');
                    if (charPos < TOKEN_SIZE - 1) { words[menuWordCount][charPos] = character; charPos++; }
                    menuPos++;
                }
                words[menuWordCount][charPos] = '\0';
            } else {
                while (inputLine[menuPos] != '\0' && inputLine[menuPos] != ' ') menuPos++;
            }
            menuWordCount++;
        }
        for (int tokenIndex = 0; tokenIndex < MAX_TOKENS; tokenIndex++) {
            numberIsValid[tokenIndex] = false;
            numberValue[tokenIndex] = 0;
            if (tokenIndex < menuWordCount && words[tokenIndex][0] != '\0') {
                bool allDigits = true;
                int number = 0;
                for (int charPos = 0; words[tokenIndex][charPos] != '\0'; charPos++) {
                    char character = words[tokenIndex][charPos];
                    if (character < '0' || character > '9') allDigits = false;
                    else { number = number * 10 + (character - '0'); if (number > 9999) number = 9999; }
                }
                numberIsValid[tokenIndex] = allDigits;
                numberValue[tokenIndex] = number;
            }
        }

        int choice = (menuWordCount == 1 && numberIsValid[0]) ? numberValue[0] : -1;
        if (choice < 0) {
            cout << "Please type a number.\n";
            continue;
        }
        if (choice > 3) {
            cout << "Please choose a number from 0 to 3.\n";
            continue;
        }

        if (menuScreen == 0) {
            if (choice == 0) break;
            if (choice == 1) {
                menuScreen = 1;
            } else if (choice == 2) {
                cout << "\nHOW TO PLAY\n";
                cout << "Rotate (R row col) or swap (S row col U/D/L/R) tiles so energy flows from S to a B.\n";
                cout << "Each completed circuit scores and its wires are replaced. Reach the target before the moves run out.\n";
                cout << "Rows and columns are 1 to 8. H gives a hint, HELP lists the commands, Q quits without a score.\n";
            } else {
                cout << "\nHIGH SCORES\n";
                if (highCount == 0) cout << "No levels completed yet.\n";
                for (int i = 0; i < highCount; i++) {
                    cout << (i + 1) << ". " << highNames[i] << "  " << highScores[i]
                         << "  level " << highLevels[i] << "\n";
                }
            }
            continue;
        }

        if (choice == 0) {
            menuScreen = 0;
            continue;
        }

        // PLAY A LEVEL
        int levelIndex = choice - 1;
        int movesLeft = LEVEL_MOVES[levelIndex];
        int target = LEVEL_TARGET[levelIndex];
        int hintsLeft = LEVEL_HINTS[levelIndex];
        int score = 0;
        int bestStage = 0;
        int cascadeMoves = 0;
        int levelResult = 0;
        bool askingQuit = false;

        // Set up the starting board
        if (DEV_TEST != 0) {
            for (int row = 0; row < ROWS; row++) {
                for (int col = 0; col < COLS; col++) {
                    char code = TEST_BOARD[DEV_TEST - 1][row][2 * col];
                    for (int tile = 0; tile < TILE_TYPES; tile++) {
                        if (TILE_CODE[tile] == code) tileType[row][col] = tile;
                    }
                    tileRotation[row][col] = TEST_BOARD[DEV_TEST - 1][row][2 * col + 1] - '0';
                }
            }
        } else {
            int tries = 0;
            bool hasCircuit = true;
            while (hasCircuit && tries < START_TRIES) {
                tries++;
                for (int row = 0; row < ROWS; row++) {
                    for (int col = 0; col < COLS; col++) {
                        char lay = LEVEL_LAYOUT[levelIndex][row][col];
                        if (lay == 'S') {
                            tileType[row][col] = SOURCE; tileRotation[row][col] = 0;
                        } else if (lay == 'B') {
                            tileType[row][col] = BATTERY; tileRotation[row][col] = 0;
                        } else {
                            int pick = rand() % 100;
                            if (pick < GEN_WEIGHT[0]) tileType[row][col] = STRAIGHT;
                            else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1]) tileType[row][col] = CORNER;
                            else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2]) tileType[row][col] = TEE;
                            else tileType[row][col] = CROSS;
                            tileRotation[row][col] = rand() % 4;
                        }
                    }
                }

                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++) isPowered[row][col] = false;
                int head = 0, tail = 0;
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++)
                        if (tileType[row][col] == SOURCE) {
                            isPowered[row][col] = true;
                            queueRow[tail] = row; queueCol[tail] = col; tail++;
                        }
                while (head < tail) {
                    int row = queueRow[head], col = queueCol[head];
                    head++;
                    for (int side = 0; side < DIRS; side++) {
                        int nextRow = row + ROW_STEP[side], nextCol = col + COL_STEP[side];
                        if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) continue;
                        if (isPowered[nextRow][nextCol]) continue;
                        int back = (side + 2) % DIRS;
                        bool here = BASE_OPEN[tileType[row][col]][(side - tileRotation[row][col] + 4) % 4];
                        bool there = BASE_OPEN[tileType[nextRow][nextCol]][(back - tileRotation[nextRow][nextCol] + 4) % 4];
                        if (here && there) {
                            isPowered[nextRow][nextCol] = true;
                            queueRow[tail] = nextRow; queueCol[tail] = nextCol; tail++;
                        }
                    }
                }
                poweredTiles = 0; poweredBatteries = 0;
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++)
                        if (isPowered[row][col]) {
                            if (tileType[row][col] == BATTERY) poweredBatteries++;
                            else if (tileType[row][col] != SOURCE) poweredTiles++;
                        }
                hasCircuit = (poweredBatteries > 0);
            }
        }

        // Level loop: one pass for each command
        while (levelResult == 0) {

            if (!askingQuit) {
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++) isPowered[row][col] = false;
                int head = 0, tail = 0;
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++)
                        if (tileType[row][col] == SOURCE) {
                            isPowered[row][col] = true;
                            queueRow[tail] = row; queueCol[tail] = col; tail++;
                        }
                while (head < tail) {
                    int row = queueRow[head], col = queueCol[head];
                    head++;
                    for (int side = 0; side < DIRS; side++) {
                        int nextRow = row + ROW_STEP[side], nextCol = col + COL_STEP[side];
                        if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) continue;
                        if (isPowered[nextRow][nextCol]) continue;
                        int back = (side + 2) % DIRS;
                        bool here = BASE_OPEN[tileType[row][col]][(side - tileRotation[row][col] + 4) % 4];
                        bool there = BASE_OPEN[tileType[nextRow][nextCol]][(back - tileRotation[nextRow][nextCol] + 4) % 4];
                        if (here && there) {
                            isPowered[nextRow][nextCol] = true;
                            queueRow[tail] = nextRow; queueCol[tail] = nextCol; tail++;
                        }
                    }
                }
                poweredTiles = 0; poweredBatteries = 0;
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++)
                        if (isPowered[row][col]) {
                            if (tileType[row][col] == BATTERY) poweredBatteries++;
                            else if (tileType[row][col] != SOURCE) poweredTiles++;
                        }

                // Draw the screen
                cout << "\nLevel " << (levelIndex + 1) << ": " << LEVEL_NAME[levelIndex]
                     << "   Player: " << playerName << "\n";
                cout << "Moves left: " << movesLeft << "/" << LEVEL_MOVES[levelIndex]
                     << "   Score: " << score << "/" << target
                     << "   Hints left: " << hintsLeft << "\n\n";
                cout << "    ";
                for (int col = 0; col < COLS; col++) cout << "  " << (col + 1) << "  ";
                cout << "\n";
                for (int row = 0; row < ROWS; row++) {
                    for (int pieceLine = 0; pieceLine < 3; pieceLine++) {
                        if (pieceLine == 1) cout << setw(3) << (row + 1) << " ";
                        else cout << "    ";
                        for (int col = 0; col < COLS; col++) {
                            int tile = tileType[row][col];
                            int tileRot = tileRotation[row][col];
                            int armC[DIRS];
                            for (int side = 0; side < DIRS; side++) {
                                armC[side] = -1;
                                if (BASE_OPEN[tile][(side - tileRot + 4) % 4]) {
                                    int nextRow = row + ROW_STEP[side], nextCol = col + COL_STEP[side];
                                    bool inside = (nextRow >= 0 && nextRow < ROWS && nextCol >= 0 && nextCol < COLS);
                                    bool joins = false;
                                    if (inside) {
                                        int back = (side + 2) % DIRS;
                                        joins = BASE_OPEN[tileType[nextRow][nextCol]][(back - tileRotation[nextRow][nextCol] + 4) % 4];
                                    }
                                    bool connected = inside && joins;
                                    if (isPowered[row][col]) armC[side] = connected ? C_YELLOW : C_RED;
                                    else armC[side] = connected ? C_WHITE : C_GREY;
                                }
                            }
                            char centre;
                            int centreC;
                            if (tile == SOURCE) { centre = 'S'; centreC = C_PURPLE; }
                            else if (tile == BATTERY) { centre = 'B'; centreC = isPowered[row][col] ? C_GREEN : C_BLUE; }
                            else if (isPowered[row][col]) { centre = '*'; centreC = C_YELLOW; }
                            else {
                                centreC = C_WHITE;
                                if (tile == STRAIGHT) centre = (tileRot % 2 == 0) ? '|' : '-';
                                else centre = '+';
                            }
                            if (pieceLine == 0) {
                                cout << "  ";
                                if (armC[UP] >= 0) cout << COL_CODE[armC[UP]] << '|'; else cout << ' ';
                                cout << "  ";
                            } else if (pieceLine == 1) {
                                if (armC[LEFT] >= 0) cout << COL_CODE[armC[LEFT]] << '-'; else cout << ' ';
                                cout << ' ' << COL_CODE[centreC] << centre << COL_CODE[C_RESET] << ' ';
                                if (armC[RIGHT] >= 0) cout << COL_CODE[armC[RIGHT]] << '-'; else cout << ' ';
                            } else {
                                cout << "  ";
                                if (armC[DOWN] >= 0) cout << COL_CODE[armC[DOWN]] << '|'; else cout << ' ';
                                cout << "  ";
                            }
                            cout << COL_CODE[C_RESET];
                        }
                        cout << "\n";
                    }
                }
                cout << "Commands: R row col | S row col U/D/L/R | H hint | HELP | Q quit\n> ";
            } else {
                cout << "Quit this level? Your score will not be saved. (Y/N): ";
            }

            // Read and check the command
            if (!cin.getline(inputLine, LINE_SIZE)) {
                if (cin.eof()) return 0;
                cin.clear();
                cin.ignore(100000, '\n');
                cout << "That line is too long. Please type a shorter one.\n";
                continue;
            }

            int wordCount = 0;
            int pos = 0;
            while (inputLine[pos] != '\0') {
                while (inputLine[pos] == ' ') pos++;
                if (inputLine[pos] == '\0') break;
                if (wordCount < MAX_TOKENS) {
                    int charPos = 0;
                    while (inputLine[pos] != '\0' && inputLine[pos] != ' ') {
                        char character = inputLine[pos];
                        if (character >= 'a' && character <= 'z') character = (char)(character - 'a' + 'A');
                        if (charPos < TOKEN_SIZE - 1) { words[wordCount][charPos] = character; charPos++; }
                        pos++;
                    }
                    words[wordCount][charPos] = '\0';
                } else {
                    while (inputLine[pos] != '\0' && inputLine[pos] != ' ') pos++;
                }
                wordCount++;
            }
            for (int tokenIndex = 0; tokenIndex < MAX_TOKENS; tokenIndex++) {
                numberIsValid[tokenIndex] = false;
                numberValue[tokenIndex] = 0;
                if (tokenIndex < wordCount && words[tokenIndex][0] != '\0') {
                    bool allDigits = true;
                    int number = 0;
                    for (int charPos = 0; words[tokenIndex][charPos] != '\0'; charPos++) {
                        char character = words[tokenIndex][charPos];
                        if (character < '0' || character > '9') allDigits = false;
                        else { number = number * 10 + (character - '0'); if (number > 9999) number = 9999; }
                    }
                    numberIsValid[tokenIndex] = allDigits;
                    numberValue[tokenIndex] = number;
                }
            }

            if (askingQuit) {
                askingQuit = false;
                if (wordCount >= 1 && (strcmp(words[0], "Y") == 0 || strcmp(words[0], "YES") == 0)) {
                    levelResult = 3;
                    cout << "Level quit. No score saved.\n";
                } else {
                    cout << "OK. Back to the game.\n";
                }
                continue;
            }

            if (wordCount == 0) {
                cout << "Type a command. HELP shows the list.\n";
                continue;
            }

            bool moved = false;
            int messageKind = 0;
            int moveRow = 0, moveCol = 0, swapRow = 0, swapCol = 0;

            if (strcmp(words[0], "R") == 0 || strcmp(words[0], "ROTATE") == 0) {
                if (wordCount != 3 || !numberIsValid[1] || !numberIsValid[2]) {
                    cout << "Usage: R row col\n";
                } else if (numberValue[1] < 1 || numberValue[1] > ROWS || numberValue[2] < 1 || numberValue[2] > COLS) {
                    cout << "Row and column must be 1 to 8.\n";
                } else {
                    int row = numberValue[1] - 1, col = numberValue[2] - 1;
                    if (tileType[row][col] == SOURCE || tileType[row][col] == BATTERY) {
                        cout << "That tile is fixed and cannot be rotated.\n";
                    } else if (tileType[row][col] == CROSS) {
                        cout << "A cross looks the same in every direction, so turning it does nothing.\n";
                    } else {
                        tileRotation[row][col] = (tileRotation[row][col] + 1) % 4;
                        moved = true;
                        messageKind = 1; moveRow = row; moveCol = col;
                    }
                }

            } else if (strcmp(words[0], "S") == 0 || strcmp(words[0], "SWAP") == 0) {
                int direction = -1;
                if (wordCount == 4) {
                    if (strcmp(words[3], "U") == 0 || strcmp(words[3], "UP") == 0) direction = UP;
                    else if (strcmp(words[3], "R") == 0 || strcmp(words[3], "RIGHT") == 0) direction = RIGHT;
                    else if (strcmp(words[3], "D") == 0 || strcmp(words[3], "DOWN") == 0) direction = DOWN;
                    else if (strcmp(words[3], "L") == 0 || strcmp(words[3], "LEFT") == 0) direction = LEFT;
                }
                if (wordCount != 4 || !numberIsValid[1] || !numberIsValid[2] || direction < 0) {
                    cout << "Usage: S row col U/D/L/R\n";
                } else {
                    int row = numberValue[1] - 1, col = numberValue[2] - 1;
                    int row2 = row + ROW_STEP[direction], col2 = col + COL_STEP[direction];
                    bool inside = (row >= 0 && row < ROWS && col >= 0 && col < COLS &&
                                   row2 >= 0 && row2 < ROWS && col2 >= 0 && col2 < COLS);
                    if (!inside) {
                        cout << "Both tiles must be on the board.\n";
                    } else if (tileType[row][col] == SOURCE || tileType[row][col] == BATTERY ||
                               tileType[row2][col2] == SOURCE || tileType[row2][col2] == BATTERY) {
                        cout << "Fixed tiles (S and B) cannot be swapped.\n";
                    } else {
                        bool same = true;
                        for (int side = 0; side < DIRS; side++) {
                            bool a = BASE_OPEN[tileType[row][col]][(side - tileRotation[row][col] + 4) % 4];
                            bool b = BASE_OPEN[tileType[row2][col2]][(side - tileRotation[row2][col2] + 4) % 4];
                            if (a != b) same = false;
                        }
                        if (same) {
                            cout << "The two tiles are identical, so swapping them changes nothing.\n";
                        } else {
                            int tempType = tileType[row][col]; tileType[row][col] = tileType[row2][col2]; tileType[row2][col2] = tempType;
                            int tempRot = tileRotation[row][col]; tileRotation[row][col] = tileRotation[row2][col2]; tileRotation[row2][col2] = tempRot;
                            moved = true;
                            messageKind = 2; moveRow = row; moveCol = col; swapRow = row2; swapCol = col2;
                        }
                    }
                }

            } else if (strcmp(words[0], "H") == 0 || strcmp(words[0], "HINT") == 0) {
                if (hintsLeft == 0) {
                    cout << "No hints left in this level.\n";
                } else {
                    hintsLeft--;
                    bool completes = false;
                    int foundKind = 0, foundRow = 0, foundCol = 0;
                    int bestKind = -1, bestRow = 0, bestCol = 0;
                    int bestTiles = poweredTiles;
                    for (int row = 0; row < ROWS && !completes; row++) {
                        for (int col = 0; col < COLS && !completes; col++) {
                            for (int moveKind = 0; moveKind < 3 && !completes; moveKind++) {
                                int row2 = row, col2 = col;
                                if (moveKind == 1) col2 = col + 1;
                                if (moveKind == 2) row2 = row + 1;
                                bool legal;
                                if (moveKind == 0) {
                                    legal = (tileType[row][col] != SOURCE && tileType[row][col] != BATTERY && tileType[row][col] != CROSS);
                                } else {
                                    legal = (row2 < ROWS && col2 < COLS);
                                    if (legal) {
                                        legal = (tileType[row][col] != SOURCE && tileType[row][col] != BATTERY &&
                                                 tileType[row2][col2] != SOURCE && tileType[row2][col2] != BATTERY);
                                    }
                                    if (legal) {
                                        bool same = true;
                                        for (int side = 0; side < DIRS; side++) {
                                            bool a = BASE_OPEN[tileType[row][col]][(side - tileRotation[row][col] + 4) % 4];
                                            bool b = BASE_OPEN[tileType[row2][col2]][(side - tileRotation[row2][col2] + 4) % 4];
                                            if (a != b) same = false;
                                        }
                                        if (same) legal = false;
                                    }
                                }
                                if (!legal) continue;

                                for (int a = 0; a < ROWS; a++)
                                    for (int b = 0; b < COLS; b++) {
                                        copyType[a][b] = tileType[a][b];
                                        copyRotation[a][b] = tileRotation[a][b];
                                    }
                                if (moveKind == 0) {
                                    copyRotation[row][col] = (copyRotation[row][col] + 1) % 4;
                                } else {
                                    int tempType = copyType[row][col]; copyType[row][col] = copyType[row2][col2]; copyType[row2][col2] = tempType;
                                    int tempRot = copyRotation[row][col]; copyRotation[row][col] = copyRotation[row2][col2]; copyRotation[row2][col2] = tempRot;
                                }

                                for (int a = 0; a < ROWS; a++)
                                    for (int b = 0; b < COLS; b++) copyPowered[a][b] = false;
                                int head = 0, tail = 0;
                                for (int a = 0; a < ROWS; a++)
                                    for (int b = 0; b < COLS; b++)
                                        if (copyType[a][b] == SOURCE) {
                                            copyPowered[a][b] = true;
                                            queueRow[tail] = a; queueCol[tail] = b; tail++;
                                        }
                                while (head < tail) {
                                    int a = queueRow[head], b = queueCol[head];
                                    head++;
                                    for (int side = 0; side < DIRS; side++) {
                                        int na = a + ROW_STEP[side], nb = b + COL_STEP[side];
                                        if (na < 0 || na >= ROWS || nb < 0 || nb >= COLS) continue;
                                        if (copyPowered[na][nb]) continue;
                                        int back = (side + 2) % DIRS;
                                        bool here = BASE_OPEN[copyType[a][b]][(side - copyRotation[a][b] + 4) % 4];
                                        bool there = BASE_OPEN[copyType[na][nb]][(back - copyRotation[na][nb] + 4) % 4];
                                        if (here && there) {
                                            copyPowered[na][nb] = true;
                                            queueRow[tail] = na; queueCol[tail] = nb; tail++;
                                        }
                                    }
                                }
                                copyTiles = 0; copyBatteries = 0;
                                for (int a = 0; a < ROWS; a++)
                                    for (int b = 0; b < COLS; b++)
                                        if (copyPowered[a][b]) {
                                            if (copyType[a][b] == BATTERY) copyBatteries++;
                                            else if (copyType[a][b] != SOURCE) copyTiles++;
                                        }

                                if (copyBatteries > 0) {
                                    completes = true;
                                    foundKind = moveKind; foundRow = row; foundCol = col;
                                } else if (copyTiles > bestTiles) {
                                    bestTiles = copyTiles;
                                    bestKind = moveKind; bestRow = row; bestCol = col;
                                }
                            }
                        }
                    }
                    cout << "Hint: ";
                    if (completes) {
                        if (foundKind == 0) cout << "R " << (foundRow + 1) << " " << (foundCol + 1);
                        else cout << "S " << (foundRow + 1) << " " << (foundCol + 1) << (foundKind == 1 ? " R" : " D");
                        cout << " completes a circuit.\n";
                    } else if (bestKind >= 0) {
                        if (bestKind == 0) cout << "R " << (bestRow + 1) << " " << (bestCol + 1);
                        else cout << "S " << (bestRow + 1) << " " << (bestCol + 1) << (bestKind == 1 ? " R" : " D");
                        cout << " grows the powered network to " << bestTiles << " tiles.\n";
                    } else {
                        cout << "no single move helps. Try to build a path toward a battery.\n";
                    }
                }

            } else if (strcmp(words[0], "HELP") == 0) {
                cout << "Commands:  R row col (rotate, 1 move)   S row col U/D/L/R (swap, 1 move)\n";
                cout << "           H (hint, free)   HELP (this list, free)   Q (quit, asks Y/N)\n";
                cout << "Tiles:     I straight, L corner, T T-junction, X cross, S source, B battery\n";
                cout << "Symbols:   * powered wire, | or - unpowered straight, + corner/T/cross\n";

            } else if (strcmp(words[0], "Q") == 0 || strcmp(words[0], "QUIT") == 0) {
                askingQuit = true;

            } else {
                cout << "Unknown command. Type HELP for the list.\n";
            }

            // After a move: use it up, then score the cascades
            if (moved) {
                movesLeft--;

                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++) isPowered[row][col] = false;
                int head = 0, tail = 0;
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++)
                        if (tileType[row][col] == SOURCE) {
                            isPowered[row][col] = true;
                            queueRow[tail] = row; queueCol[tail] = col; tail++;
                        }
                while (head < tail) {
                    int row = queueRow[head], col = queueCol[head];
                    head++;
                    for (int side = 0; side < DIRS; side++) {
                        int nextRow = row + ROW_STEP[side], nextCol = col + COL_STEP[side];
                        if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) continue;
                        if (isPowered[nextRow][nextCol]) continue;
                        int back = (side + 2) % DIRS;
                        bool here = BASE_OPEN[tileType[row][col]][(side - tileRotation[row][col] + 4) % 4];
                        bool there = BASE_OPEN[tileType[nextRow][nextCol]][(back - tileRotation[nextRow][nextCol] + 4) % 4];
                        if (here && there) {
                            isPowered[nextRow][nextCol] = true;
                            queueRow[tail] = nextRow; queueCol[tail] = nextCol; tail++;
                        }
                    }
                }
                poweredTiles = 0; poweredBatteries = 0;
                for (int row = 0; row < ROWS; row++)
                    for (int col = 0; col < COLS; col++)
                        if (isPowered[row][col]) {
                            if (tileType[row][col] == BATTERY) poweredBatteries++;
                            else if (tileType[row][col] != SOURCE) poweredTiles++;
                        }

                if (messageKind == 1) {
                    cout << "OK. Rotated the tile at row " << (moveRow + 1) << ", column " << (moveCol + 1) << ".";
                } else {
                    cout << "OK. Swapped the tiles at row " << (moveRow + 1) << ", column " << (moveCol + 1)
                         << " and row " << (swapRow + 1) << ", column " << (swapCol + 1) << ".";
                }
                if (poweredBatteries == 0) cout << " No circuit yet.";
                cout << "\n";

                int stage = 0;
                while (poweredBatteries > 0 && stage < MAX_STAGES) {
                    stage++;
                    int multiplier = (stage < MAX_MULTIPLIER) ? stage : MAX_MULTIPLIER;
                    int points = poweredTiles * POINTS_PER_TILE * multiplier + poweredBatteries * POINTS_BATTERY;
                    score += points;
                    cout << "Stage " << stage << " (x" << multiplier << "): " << poweredTiles << " tiles x "
                         << POINTS_PER_TILE << " x " << multiplier << " + " << poweredBatteries << " battery x "
                         << POINTS_BATTERY << " = " << points << " points. Score " << score << "\n";

                    for (int row = 0; row < ROWS; row++) {
                        for (int col = 0; col < COLS; col++) {
                            if (isPowered[row][col] && tileType[row][col] != SOURCE && tileType[row][col] != BATTERY) {
                                int pick = rand() % 100;
                                if (pick < GEN_WEIGHT[0]) tileType[row][col] = STRAIGHT;
                                else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1]) tileType[row][col] = CORNER;
                                else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2]) tileType[row][col] = TEE;
                                else tileType[row][col] = CROSS;
                                tileRotation[row][col] = rand() % 4;
                            }
                        }
                    }

                    for (int row = 0; row < ROWS; row++)
                        for (int col = 0; col < COLS; col++) isPowered[row][col] = false;
                    head = 0; tail = 0;
                    for (int row = 0; row < ROWS; row++)
                        for (int col = 0; col < COLS; col++)
                            if (tileType[row][col] == SOURCE) {
                                isPowered[row][col] = true;
                                queueRow[tail] = row; queueCol[tail] = col; tail++;
                            }
                    while (head < tail) {
                        int row = queueRow[head], col = queueCol[head];
                        head++;
                        for (int side = 0; side < DIRS; side++) {
                            int nextRow = row + ROW_STEP[side], nextCol = col + COL_STEP[side];
                            if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS) continue;
                            if (isPowered[nextRow][nextCol]) continue;
                            int back = (side + 2) % DIRS;
                            bool here = BASE_OPEN[tileType[row][col]][(side - tileRotation[row][col] + 4) % 4];
                            bool there = BASE_OPEN[tileType[nextRow][nextCol]][(back - tileRotation[nextRow][nextCol] + 4) % 4];
                            if (here && there) {
                                isPowered[nextRow][nextCol] = true;
                                queueRow[tail] = nextRow; queueCol[tail] = nextCol; tail++;
                            }
                        }
                    }
                    poweredTiles = 0; poweredBatteries = 0;
                    for (int row = 0; row < ROWS; row++)
                        for (int col = 0; col < COLS; col++)
                            if (isPowered[row][col]) {
                                if (tileType[row][col] == BATTERY) poweredBatteries++;
                                else if (tileType[row][col] != SOURCE) poweredTiles++;
                            }
                }

                if (stage > bestStage) bestStage = stage;
                if (stage >= 2) cascadeMoves++;

                if (score >= target) {
                    int bonus = movesLeft * BONUS_PER_MOVE;
                    score += bonus;
                    levelResult = 1;
                    cout << COL_CODE[C_GREEN] << "\n*** LEVEL COMPLETE! ***\n" << COL_CODE[C_WHITE];
                    cout << "Final score: " << score << " (bonus " << bonus << " for "
                         << movesLeft << " moves left)\n";
                    cout << "Moves used: " << (LEVEL_MOVES[levelIndex] - movesLeft)
                         << "   Best stage: " << bestStage
                         << "   Cascades: " << cascadeMoves << "\n";
                } else if (movesLeft == 0) {
                    levelResult = 2;
                    cout << "\n*** OUT OF MOVES ***\n";
                    cout << "Final score: " << score << "   Target: " << target << "\n";
                }
            }
        }

        // End of the level: save a win to the high-score table
        if (levelResult == 1) {
            int pos = 0;
            while (pos < highCount && highScores[pos] >= score) pos++;
            if (pos < MAX_SCORES) {
                int last = (highCount < MAX_SCORES) ? highCount : MAX_SCORES - 1;
                for (int i = last; i > pos; i--) {
                    strcpy(highNames[i], highNames[i - 1]);
                    highScores[i] = highScores[i - 1];
                    highLevels[i] = highLevels[i - 1];
                }
                strcpy(highNames[pos], playerName);
                highScores[pos] = score;
                highLevels[pos] = levelIndex + 1;
                if (highCount < MAX_SCORES) highCount++;
            }
            cout << "\nHIGH SCORES\n";
            for (int i = 0; i < highCount; i++) {
                cout << (i + 1) << ". " << highNames[i] << "  " << highScores[i]
                     << "  level " << highLevels[i] << "\n";
            }
        }

        menuScreen = 0;
        cout << "\nBack to the main menu.\n";
    }

    return 0;
}
