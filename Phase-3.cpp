// Circuit Cascade - Phase 3 (functions and files)
// Student: Arham, roll number 26F-0707, section BCS-1E

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <fstream>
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
const bool USE_COLOUR = true;
const int C_RESET = 0, C_YELLOW = 1, C_RED = 2, C_WHITE = 3, C_GREY = 4,
          C_PURPLE = 5, C_BLUE = 6, C_GREEN = 7;
const char COL_CODE[8][12] = {
    "\033[0;97m", "\033[1;93m", "\033[1;91m", "\033[97m",
    "\033[90m", "\033[95m", "\033[94m", "\033[92m"
};

// Outcome and command codes
const int OUT_PLAYING = 0, OUT_WON = 1, OUT_LOST = 2, OUT_QUIT = 3;
const int CMD_FREE = 0, CMD_MOVED = 1, CMD_REFUSED = 2, CMD_QUIT = 3;

// Function list: each function is written further down.
int  readLine(char inputLine[]);
void trimSpaces(char text[]);
int  splitTokens(const char inputLine[], char words[][TOKEN_SIZE]);
bool parseInt(const char text[], int &value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int  readMenuChoice(int low, int high);
int  parseDirection(const char token[]);
bool askQuit();

bool isInside(int row, int col);
bool opensToward(int tileType, int tileRotation, int direction);
bool isConnected(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction);
void randomTile(int &tileType, int &tileRotation);
void copyBoard(const int fromType[][COLS], const int fromRot[][COLS],
               int toType[][COLS], int toRot[][COLS]);
void startLevel(int level, int tileType[][COLS], int tileRotation[][COLS]);
int  findNetwork(const int tileType[][COLS], const int tileRotation[][COLS],
                 bool isPowered[][COLS], int &batteries);

bool checkRotate(const int tileType[][COLS], int row, int col, char message[]);
bool checkSwap(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction, char message[]);
void doRotate(int tileRotation[][COLS], int row, int col);
void doSwap(int tileType[][COLS], int tileRotation[][COLS], int row, int col, int direction);
bool hasCircuit(const int tileType[][COLS], const int tileRotation[][COLS]);
int  runRotateCommand(int wordCount, char words[][TOKEN_SIZE], int tileType[][COLS], int tileRotation[][COLS]);
int  runSwapCommand(int wordCount, char words[][TOKEN_SIZE], int tileType[][COLS], int tileRotation[][COLS]);
void runHintCommand(const int tileType[][COLS], const int tileRotation[][COLS], int &hintsLeft);
int  runCommand(int wordCount, char words[][TOKEN_SIZE], int tileType[][COLS], int tileRotation[][COLS], int &hintsLeft);
int  resolveCascades(int tileType[][COLS], int tileRotation[][COLS], int &score);
void printHint(int moveKind, int row, int col, const char text[], int tiles = 0);
void findHint(const int tileType[][COLS], const int tileRotation[][COLS]);

void putColour(int charPos);
char centreChar(int tile, int tileRot, bool isPowered);
int  centreColour(int tile, bool isPowered);
int  armColour(const int tileType[][COLS], const int tileRotation[][COLS], const bool isPowered[][COLS],
               int row, int col, int direction);
void displayBoard(const int tileType[][COLS], const int tileRotation[][COLS], const bool isPowered[][COLS]);
void displayScreen(const char name[], int level, int movesLeft, int score, int hintsLeft,
                   const int tileType[][COLS], const int tileRotation[][COLS], const bool isPowered[][COLS]);
void showMenu(int menuScreen);
void showHelp();
void showHowToPlay();

bool addHighScore(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int &highCount,
                  const char name[], int score, int level);
void showHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int highCount);
void loadHighScores(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int &highCount);
void saveHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int highCount);

void printWinSummary(int score, int bonus, int movesLeft, int movesUsed, int bestStage, int cascades);
int  checkLevelEnd(int level, int movesLeft, int &score, int bestStage, int cascades);
int  playLevel(int level, const char name[], int &finalScore);
void runMainMenu(const char name[], char highNames[][NAME_SIZE], int highScores[], int highLevels[], int &highCount);

// Start the game.
int main() {
    putColour(C_YELLOW);
    cout << "============================================================================\n";
    cout << "                             CIRCUIT CASCADE\n";
    cout << "============================================================================\n";
    putColour(C_WHITE);

    srand((unsigned)time(0));
    int sysResult = system("");
    (void)sysResult;

    char highNames[MAX_SCORES][NAME_SIZE];
    int highScores[MAX_SCORES];
    int highLevels[MAX_SCORES];
    int highCount = 0;
    loadHighScores(highNames, highScores, highLevels, highCount);

    char playerName[NAME_SIZE];
    readPlayerName(playerName);
    cout << "Welcome, " << playerName << "!\n";

    runMainMenu(playerName, highNames, highScores, highLevels, highCount);
    return 0;
}

// Input: reading and checking what the player types

// Read one line of input, or handle a line that is too long.
int readLine(char inputLine[]) {
    if (cin.getline(inputLine, LINE_SIZE)) return 1;
    if (cin.eof()) exit(0);
    cin.clear();
    cin.ignore(100000, '\n');
    cout << "That line is too long. Please type a shorter one.\n";
    return 2;
}

// Remove spaces from both ends of a text.
void trimSpaces(char text[]) {
    int start = 0;
    while (text[start] == ' ') start++;
    int end = (int)strlen(text);
    while (end > start && text[end - 1] == ' ') end--;
    int entryCount = end - start;
    for (int i = 0; i < entryCount; i++) text[i] = text[start + i];
    text[entryCount] = '\0';
}

// Split a line into upper-case words.
int splitTokens(const char inputLine[], char words[][TOKEN_SIZE]) {
    int wordCount = 0, pos = 0;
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
    return wordCount;
}

// Turn a string of digits into a number.
bool parseInt(const char text[], int &value) {
    if (text[0] == '\0') return false;
    int number = 0;
    for (int charPos = 0; text[charPos] != '\0'; charPos++) {
        char character = text[charPos];
        if (character < '0' || character > '9') return false;
        number = number * 10 + (character - '0');
        if (number > 9999) number = 9999;
    }
    value = number;
    return true;
}

// Check that a name is a valid player name.
bool isValidName(const char name[]) {
    int len = (int)strlen(name);
    if (len < 1 || len > 20) return false;
    int letters = 0;
    for (int i = 0; i < len; i++) {
        char character = name[i];
        bool isLetter = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z');
        bool isDigit = (character >= '0' && character <= '9');
        if (isLetter) letters++;
        else if (!isDigit && character != ' ') return false;
    }
    return letters >= 1;
}

// Ask for the player's name until it is valid.
bool readPlayerName(char name[]) {
    char inputLine[LINE_SIZE];
    while (true) {
        cout << "Enter your name: ";
        if (readLine(inputLine) == 2) continue;
        trimSpaces(inputLine);
        if (isValidName(inputLine)) {
            strcpy(name, inputLine);
            return true;
        }
        cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
    }
}

// Read a menu number from low to high.
int readMenuChoice(int low, int high) {
    char inputLine[LINE_SIZE];
    char words[MAX_TOKENS][TOKEN_SIZE];
    cout << "Choose a number: ";
    if (readLine(inputLine) == 2) return -1;
    int wordCount = splitTokens(inputLine, words);
    int number = 0;
    if (wordCount != 1 || !parseInt(words[0], number)) {
        cout << "Please type a number.\n";
        return -1;
    }
    if (number < low || number > high) {
        cout << "Please choose a number from " << low << " to " << high << ".\n";
        return -1;
    }
    return number;
}

// Turn U, D, L or R into a direction.
int parseDirection(const char token[]) {
    if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0) return UP;
    if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0) return RIGHT;
    if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0) return DOWN;
    if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0) return LEFT;
    return -1;
}

// Ask whether to quit the level.
bool askQuit() {
    char inputLine[LINE_SIZE];
    char words[MAX_TOKENS][TOKEN_SIZE];
    cout << "Quit this level? Your score will not be saved. (Y/N): ";
    if (readLine(inputLine) == 2) return false;
    int wordCount = splitTokens(inputLine, words);
    if (wordCount >= 1 && (strcmp(words[0], "Y") == 0 || strcmp(words[0], "YES") == 0)) {
        cout << "Level quit. No score saved.\n";
        return true;
    }
    cout << "OK. Back to the game.\n";
    return false;
}

// Board and power: tiles, starting boards and the power search

// Check that a square is on the board.
bool isInside(int row, int col) {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

// Check whether a tile is open in one direction.
bool opensToward(int tileType, int tileRotation, int direction) {
    return BASE_OPEN[tileType][(direction - tileRotation + 4) % 4];
}

// Check whether two neighbouring tiles join up.
bool isConnected(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction) {
    int nextRow = row + ROW_STEP[direction], nextCol = col + COL_STEP[direction];
    if (!isInside(nextRow, nextCol)) return false;
    int back = (direction + 2) % DIRS;
    return opensToward(tileType[row][col], tileRotation[row][col], direction) && opensToward(tileType[nextRow][nextCol], tileRotation[nextRow][nextCol], back);
}

// Pick a random tile and turn.
void randomTile(int &tileType, int &tileRotation) {
    int pick = rand() % 100;
    if (pick < GEN_WEIGHT[0]) tileType = STRAIGHT;
    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1]) tileType = CORNER;
    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2]) tileType = TEE;
    else tileType = CROSS;
    tileRotation = rand() % 4;
}

// Copy the whole board into another board.
void copyBoard(const int fromType[][COLS], const int fromRot[][COLS],
               int toType[][COLS], int toRot[][COLS]) {
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++) {
            toType[row][col] = fromType[row][col];
            toRot[row][col] = fromRot[row][col];
        }
}

// Build the starting board for a level.
void startLevel(int level, int tileType[][COLS], int tileRotation[][COLS]) {
    if (DEV_TEST != 0) {
        for (int row = 0; row < ROWS; row++)
            for (int col = 0; col < COLS; col++) {
                char code = TEST_BOARD[DEV_TEST - 1][row][2 * col];
                for (int tile = 0; tile < TILE_TYPES; tile++)
                    if (TILE_CODE[tile] == code) tileType[row][col] = tile;
                tileRotation[row][col] = TEST_BOARD[DEV_TEST - 1][row][2 * col + 1] - '0';
            }
        return;
    }
    bool isPowered[ROWS][COLS];
    int batteries = 1;
    int tries = 0;
    while (batteries > 0 && tries < START_TRIES) {
        tries++;
        for (int row = 0; row < ROWS; row++)
            for (int col = 0; col < COLS; col++) {
                char lay = LEVEL_LAYOUT[level][row][col];
                if (lay == 'S') { tileType[row][col] = SOURCE; tileRotation[row][col] = 0; }
                else if (lay == 'B') { tileType[row][col] = BATTERY; tileRotation[row][col] = 0; }
                else randomTile(tileType[row][col], tileRotation[row][col]);
            }
        findNetwork(tileType, tileRotation, isPowered, batteries);
    }
}

// Find every square that has power, and count them.
int findNetwork(const int tileType[][COLS], const int tileRotation[][COLS],
                bool isPowered[][COLS], int &batteries) {
    int queueRow[CELLS], queueCol[CELLS];
    int head = 0, tail = 0;
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++) {
            isPowered[row][col] = false;
            if (tileType[row][col] == SOURCE) {
                isPowered[row][col] = true;
                queueRow[tail] = row; queueCol[tail] = col; tail++;
            }
        }
    while (head < tail) {
        int row = queueRow[head], col = queueCol[head];
        head++;
        for (int side = 0; side < DIRS; side++) {
            int nextRow = row + ROW_STEP[side], nextCol = col + COL_STEP[side];
            if (isInside(nextRow, nextCol) && !isPowered[nextRow][nextCol] && isConnected(tileType, tileRotation, row, col, side)) {
                isPowered[nextRow][nextCol] = true;
                queueRow[tail] = nextRow; queueCol[tail] = nextCol; tail++;
            }
        }
    }
    int tiles = 0;
    batteries = 0;
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++)
            if (isPowered[row][col]) {
                if (tileType[row][col] == BATTERY) batteries++;
                else if (tileType[row][col] != SOURCE) tiles++;
            }
    return tiles;
}

// Moves, cascades and hints

// Check whether a tile can be turned.
bool checkRotate(const int tileType[][COLS], int row, int col, char message[]) {
    if (tileType[row][col] == SOURCE || tileType[row][col] == BATTERY) {
        strcpy(message, "That tile is fixed and cannot be rotated.");
        return false;
    }
    if (tileType[row][col] == CROSS) {
        strcpy(message, "A cross looks the same in every direction, so turning it does nothing.");
        return false;
    }
    return true;
}

// Check whether two tiles can be swapped.
bool checkSwap(const int tileType[][COLS], const int tileRotation[][COLS], int row, int col, int direction, char message[]) {
    int row2 = row + ROW_STEP[direction], col2 = col + COL_STEP[direction];
    if (!isInside(row, col) || !isInside(row2, col2)) {
        strcpy(message, "Both tiles must be on the board.");
        return false;
    }
    if (tileType[row][col] == SOURCE || tileType[row][col] == BATTERY ||
        tileType[row2][col2] == SOURCE || tileType[row2][col2] == BATTERY) {
        strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
        return false;
    }
    bool same = true;
    for (int side = 0; side < DIRS; side++)
        if (opensToward(tileType[row][col], tileRotation[row][col], side) != opensToward(tileType[row2][col2], tileRotation[row2][col2], side))
            same = false;
    if (same) {
        strcpy(message, "The two tiles are identical, so swapping them changes nothing.");
        return false;
    }
    return true;
}

// Turn a tile one quarter turn.
void doRotate(int tileRotation[][COLS], int row, int col) {
    tileRotation[row][col] = (tileRotation[row][col] + 1) % 4;
}

// Swap two neighbouring tiles.
void doSwap(int tileType[][COLS], int tileRotation[][COLS], int row, int col, int direction) {
    int row2 = row + ROW_STEP[direction], col2 = col + COL_STEP[direction];
    int tile = tileType[row][col]; tileType[row][col] = tileType[row2][col2]; tileType[row2][col2] = tile;
    int tileRot = tileRotation[row][col]; tileRotation[row][col] = tileRotation[row2][col2]; tileRotation[row2][col2] = tileRot;
}

// Check whether a battery has power.
bool hasCircuit(const int tileType[][COLS], const int tileRotation[][COLS]) {
    bool isPowered[ROWS][COLS];
    int batteries = 0;
    findNetwork(tileType, tileRotation, isPowered, batteries);
    return batteries > 0;
}

// Run the R command.
int runRotateCommand(int wordCount, char words[][TOKEN_SIZE], int tileType[][COLS], int tileRotation[][COLS]) {
    int row = 0, col = 0;
    char message[LINE_SIZE];
    if (wordCount != 3 || !parseInt(words[1], row) || !parseInt(words[2], col)) {
        cout << "Usage: R row col\n";
        return CMD_REFUSED;
    }
    if (row < 1 || row > ROWS || col < 1 || col > COLS) {
        cout << "Row and column must be 1 to 8.\n";
        return CMD_REFUSED;
    }
    if (!checkRotate(tileType, row - 1, col - 1, message)) {
        cout << message << "\n";
        return CMD_REFUSED;
    }
    doRotate(tileRotation, row - 1, col - 1);
    cout << "OK. Rotated the tile at row " << row << ", column " << col << ".";
    if (!hasCircuit(tileType, tileRotation)) cout << " No circuit yet.";
    cout << "\n";
    return CMD_MOVED;
}

// Run the S command.
int runSwapCommand(int wordCount, char words[][TOKEN_SIZE], int tileType[][COLS], int tileRotation[][COLS]) {
    int row = 0, col = 0;
    char message[LINE_SIZE];
    int direction = (wordCount == 4) ? parseDirection(words[3]) : -1;
    if (wordCount != 4 || !parseInt(words[1], row) || !parseInt(words[2], col) || direction < 0) {
        cout << "Usage: S row col U/D/L/R\n";
        return CMD_REFUSED;
    }
    if (row < 1 || row > ROWS || col < 1 || col > COLS) {
        cout << "Both tiles must be on the board.\n";
        return CMD_REFUSED;
    }
    if (!checkSwap(tileType, tileRotation, row - 1, col - 1, direction, message)) {
        cout << message << "\n";
        return CMD_REFUSED;
    }
    doSwap(tileType, tileRotation, row - 1, col - 1, direction);
    cout << "OK. Swapped the tiles at row " << row << ", column " << col
         << " and row " << (row + ROW_STEP[direction]) << ", column " << (col + COL_STEP[direction]) << ".";
    if (!hasCircuit(tileType, tileRotation)) cout << " No circuit yet.";
    cout << "\n";
    return CMD_MOVED;
}

// Run the H command.
void runHintCommand(const int tileType[][COLS], const int tileRotation[][COLS], int &hintsLeft) {
    if (hintsLeft == 0) {
        cout << "No hints left in this level.\n";
        return;
    }
    hintsLeft--;
    findHint(tileType, tileRotation);
}

// Send the typed command to the right function.
int runCommand(int wordCount, char words[][TOKEN_SIZE], int tileType[][COLS], int tileRotation[][COLS], int &hintsLeft) {
    if (strcmp(words[0], "R") == 0 || strcmp(words[0], "ROTATE") == 0)
        return runRotateCommand(wordCount, words, tileType, tileRotation);
    if (strcmp(words[0], "S") == 0 || strcmp(words[0], "SWAP") == 0)
        return runSwapCommand(wordCount, words, tileType, tileRotation);
    if (strcmp(words[0], "H") == 0 || strcmp(words[0], "HINT") == 0) {
        runHintCommand(tileType, tileRotation, hintsLeft);
        return CMD_FREE;
    }
    if (strcmp(words[0], "HELP") == 0) {
        showHelp();
        return CMD_FREE;
    }
    if (strcmp(words[0], "Q") == 0 || strcmp(words[0], "QUIT") == 0)
        return askQuit() ? CMD_QUIT : CMD_FREE;
    cout << "Unknown command. Type HELP for the list.\n";
    return CMD_REFUSED;
}

// Score each circuit and replace its wires until no more power.
int resolveCascades(int tileType[][COLS], int tileRotation[][COLS], int &score) {
    bool isPowered[ROWS][COLS];
    int batteries = 0;
    int tiles = findNetwork(tileType, tileRotation, isPowered, batteries);
    int stage = 0;
    while (batteries > 0 && stage < MAX_STAGES) {
        stage++;
        int multiplier = (stage < MAX_MULTIPLIER) ? stage : MAX_MULTIPLIER;
        int points = tiles * POINTS_PER_TILE * multiplier + batteries * POINTS_BATTERY;
        score += points;
        cout << "Stage " << stage << " (x" << multiplier << "): " << tiles << " tiles x "
             << POINTS_PER_TILE << " x " << multiplier << " + " << batteries << " battery x "
             << POINTS_BATTERY << " = " << points << " points. Score " << score << "\n";
        for (int row = 0; row < ROWS; row++)
            for (int col = 0; col < COLS; col++)
                if (isPowered[row][col] && tileType[row][col] != SOURCE && tileType[row][col] != BATTERY)
                    randomTile(tileType[row][col], tileRotation[row][col]);
        tiles = findNetwork(tileType, tileRotation, isPowered, batteries);
    }
    return stage;
}

// Print a hint move.
void printHint(int moveKind, int row, int col, const char text[], int tiles) {
    cout << "Hint: ";
    if (moveKind == 0) cout << "R " << (row + 1) << " " << (col + 1);
    else cout << "S " << (row + 1) << " " << (col + 1) << (moveKind == 1 ? " R" : " D");
    if (tiles > 0) cout << text << tiles << " tiles.\n";
    else cout << text << "\n";
}

// Find the best move and print it as a hint.
void findHint(const int tileType[][COLS], const int tileRotation[][COLS]) {
    bool isPowered[ROWS][COLS];
    int batteries = 0;
    int curTiles = findNetwork(tileType, tileRotation, isPowered, batteries);

    bool completes = false;
    int foundKind = 0, foundRow = 0, foundCol = 0;
    int bestKind = -1, bestRow = 0, bestCol = 0, bestTiles = curTiles;

    int copyType[ROWS][COLS], copyRotation[ROWS][COLS];
    bool copyPowered[ROWS][COLS];
    char message[LINE_SIZE];

    for (int row = 0; row < ROWS && !completes; row++)
        for (int col = 0; col < COLS && !completes; col++)
            for (int moveKind = 0; moveKind < 3 && !completes; moveKind++) {
                bool legal = (moveKind == 0) ? checkRotate(tileType, row, col, message)
                                         : checkSwap(tileType, tileRotation, row, col, (moveKind == 1) ? RIGHT : DOWN, message);
                if (!legal) continue;

                copyBoard(tileType, tileRotation, copyType, copyRotation);
                if (moveKind == 0) doRotate(copyRotation, row, col);
                else doSwap(copyType, copyRotation, row, col, (moveKind == 1) ? RIGHT : DOWN);

                int copyBatteries = 0;
                int copyTiles = findNetwork(copyType, copyRotation, copyPowered, copyBatteries);
                if (copyBatteries > 0) {
                    completes = true;
                    foundKind = moveKind; foundRow = row; foundCol = col;
                } else if (copyTiles > bestTiles) {
                    bestTiles = copyTiles;
                    bestKind = moveKind; bestRow = row; bestCol = col;
                }
            }

    if (completes) printHint(foundKind, foundRow, foundCol, " completes a circuit.");
    else if (bestKind >= 0) printHint(bestKind, bestRow, bestCol, " grows the powered network to ", bestTiles);
    else cout << "Hint: no single move helps. Try to build a path toward a battery.\n";
}

// Screen: drawing the board and the menus

// Set the text colour, if colours are on.
void putColour(int colourIndex) {
    if (USE_COLOUR) cout << COL_CODE[colourIndex];
}

// Pick the letter shown in the middle of a tile.
char centreChar(int tile, int tileRot, bool isPowered) {
    if (tile == SOURCE) return 'S';
    if (tile == BATTERY) return 'B';
    if (isPowered) return '*';
    if (tile == STRAIGHT) return (tileRot % 2 == 0) ? '|' : '-';
    return '+';
}

// Pick the colour of the middle of a tile.
int centreColour(int tile, bool isPowered) {
    if (tile == SOURCE) return C_PURPLE;
    if (tile == BATTERY) return isPowered ? C_GREEN : C_BLUE;
    if (isPowered) return C_YELLOW;
    return C_WHITE;
}

// Pick the colour of one open side.
int armColour(const int tileType[][COLS], const int tileRotation[][COLS], const bool isPowered[][COLS],
              int row, int col, int direction) {
    if (!opensToward(tileType[row][col], tileRotation[row][col], direction)) return -1;
    bool connected = isConnected(tileType, tileRotation, row, col, direction);
    if (isPowered[row][col]) return connected ? C_YELLOW : C_RED;
    return connected ? C_WHITE : C_GREY;
}

// Draw the 8 by 8 board.
void displayBoard(const int tileType[][COLS], const int tileRotation[][COLS], const bool isPowered[][COLS]) {
    cout << "    ";
    for (int col = 0; col < COLS; col++) cout << "  " << (col + 1) << "  ";
    cout << "\n";
    for (int row = 0; row < ROWS; row++) {
        for (int pieceLine = 0; pieceLine < 3; pieceLine++) {
            if (pieceLine == 1) cout << setw(3) << (row + 1) << " ";
            else cout << "    ";
            for (int col = 0; col < COLS; col++) {
                int up = armColour(tileType, tileRotation, isPowered, row, col, UP);
                int right = armColour(tileType, tileRotation, isPowered, row, col, RIGHT);
                int down = armColour(tileType, tileRotation, isPowered, row, col, DOWN);
                int left = armColour(tileType, tileRotation, isPowered, row, col, LEFT);
                if (pieceLine == 0) {
                    cout << "  ";
                    if (up >= 0) { putColour(up); cout << '|'; putColour(C_RESET); } else cout << ' ';
                    cout << "  ";
                } else if (pieceLine == 1) {
                    if (left >= 0) { putColour(left); cout << '-'; putColour(C_RESET); } else cout << ' ';
                    cout << ' ';
                    putColour(centreColour(tileType[row][col], isPowered[row][col]));
                    cout << centreChar(tileType[row][col], tileRotation[row][col], isPowered[row][col]);
                    putColour(C_RESET);
                    cout << ' ';
                    if (right >= 0) { putColour(right); cout << '-'; putColour(C_RESET); } else cout << ' ';
                } else {
                    cout << "  ";
                    if (down >= 0) { putColour(down); cout << '|'; putColour(C_RESET); } else cout << ' ';
                    cout << "  ";
                }
            }
            putColour(C_RESET);
            cout << "\n";
        }
    }
}

// Draw the level header, the board and the command line.
void displayScreen(const char name[], int level, int movesLeft, int score, int hintsLeft,
                   const int tileType[][COLS], const int tileRotation[][COLS], const bool isPowered[][COLS]) {
    cout << "\nLevel " << (level + 1) << ": " << LEVEL_NAME[level]
         << "   Player: " << name << "\n";
    cout << "Moves left: " << movesLeft << "/" << LEVEL_MOVES[level]
         << "   Score: " << score << "/" << LEVEL_TARGET[level]
         << "   Hints left: " << hintsLeft << "\n\n";
    displayBoard(tileType, tileRotation, isPowered);
    cout << "Commands: R row col | S row col U/D/L/R | H hint | HELP | Q quit\n> ";
}

// Show the main menu or the level menu.
void showMenu(int menuScreen) {
    if (menuScreen == 0) {
        cout << "\n=== MAIN MENU ===\n";
        cout << " 1  Play a level\n 2  How to play\n 3  High scores\n 0  Exit\n";
        return;
    }
    cout << "\n=== LEVEL MENU ===\n";
    for (int i = 0; i < LEVELS; i++) {
        cout << " " << (i + 1) << "  " << LEVEL_NAME[i] << "  ("
             << LEVEL_MOVES[i] << " moves, target " << LEVEL_TARGET[i]
             << ", " << LEVEL_HINTS[i] << " hints)\n";
    }
    cout << " 0  Back\n";
}

// Show the command list.
void showHelp() {
    cout << "Commands:  R row col (rotate, 1 move)   S row col U/D/L/R (swap, 1 move)\n";
    cout << "           H (hint, free)   HELP (this list, free)   Q (quit, asks Y/N)\n";
    cout << "Tiles:     I straight, L corner, T T-junction, X cross, S source, B battery\n";
    cout << "Symbols:   * powered wire, | or - unpowered straight, + corner/T/cross\n";
}

// Show the how-to-play text.
void showHowToPlay() {
    cout << "\nHOW TO PLAY\n";
    cout << "Rotate (R row col) or swap (S row col U/D/L/R) tiles so energy flows from S to a B.\n";
    cout << "Each completed circuit scores and its wires are replaced. Reach the target before the moves run out.\n";
    cout << "Rows and columns are 1 to 8. H gives a hint, HELP lists the commands, Q quits without a score.\n";
}

// High scores and the file

// Add a score to the high-score table in order.
bool addHighScore(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int &highCount,
                  const char name[], int score, int level) {
    int pos = 0;
    while (pos < highCount && highScores[pos] >= score) pos++;
    if (pos >= MAX_SCORES) return false;
    int last = (highCount < MAX_SCORES) ? highCount : MAX_SCORES - 1;
    for (int i = last; i > pos; i--) {
        strcpy(highNames[i], highNames[i - 1]);
        highScores[i] = highScores[i - 1];
        highLevels[i] = highLevels[i - 1];
    }
    strcpy(highNames[pos], name);
    highScores[pos] = score;
    highLevels[pos] = level;
    if (highCount < MAX_SCORES) highCount++;
    return true;
}

// Show the high-score table.
void showHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int highCount) {
    cout << "\nHIGH SCORES\n";
    if (highCount == 0) cout << "No levels completed yet.\n";
    for (int i = 0; i < highCount; i++)
        cout << (i + 1) << ". " << highNames[i] << "  " << highScores[i] << "  level " << highLevels[i] << "\n";
}

// Load the high scores from the file, all or nothing.
void loadHighScores(char highNames[][NAME_SIZE], int highScores[], int highLevels[], int &highCount) {
    highCount = 0;
    ifstream in("highscores.txt");
    if (!in) return;

    char tempNames[MAX_SCORES][NAME_SIZE];
    int tempScores[MAX_SCORES], tempLevels[MAX_SCORES];
    int entryCount = 0;
    bool ok = true;

    in >> entryCount;
    in.ignore(1000, '\n');
    if (in.fail() || entryCount < 0 || entryCount > MAX_SCORES) ok = false;

    for (int i = 0; ok && i < entryCount; i++) {
        in.getline(tempNames[i], NAME_SIZE);
        if (in.fail() || !isValidName(tempNames[i])) { ok = false; break; }
        in >> tempScores[i] >> tempLevels[i];
        if (in.fail() || tempScores[i] < 0 || tempLevels[i] < 1 || tempLevels[i] > LEVELS) { ok = false; break; }
        in.ignore(1000, '\n');
    }

    if (!ok) {
        cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
        return;
    }
    for (int i = 0; i < entryCount; i++)
        addHighScore(highNames, highScores, highLevels, highCount, tempNames[i], tempScores[i], tempLevels[i]);
}

// Save the high-score table to the file.
void saveHighScores(const char highNames[][NAME_SIZE], const int highScores[], const int highLevels[], int highCount) {
    ofstream out("highscores.txt");
    if (!out) {
        cout << "Warning: could not save highscores.txt.\n";
        return;
    }
    out << highCount << "\n";
    for (int i = 0; i < highCount; i++)
        out << highNames[i] << "\n" << highScores[i] << " " << highLevels[i] << "\n";
}

// The game: finishing a level and running the menus

// Print the summary after a win.
void printWinSummary(int score, int bonus, int movesLeft, int movesUsed, int bestStage, int cascades) {
    putColour(C_GREEN);
    cout << "\n*** LEVEL COMPLETE! ***\n";
    putColour(C_WHITE);
    cout << "Final score: " << score << " (bonus " << bonus << " for "
         << movesLeft << " moves left)\n";
    cout << "Moves used: " << movesUsed << "   Best stage: " << bestStage
         << "   Cascades: " << cascades << "\n";
}

// Check for a win or a loss after a move.
int checkLevelEnd(int level, int movesLeft, int &score, int bestStage, int cascades) {
    if (score >= LEVEL_TARGET[level]) {
        int bonus = movesLeft * BONUS_PER_MOVE;
        score += bonus;
        printWinSummary(score, bonus, movesLeft, LEVEL_MOVES[level] - movesLeft, bestStage, cascades);
        return OUT_WON;
    }
    if (movesLeft == 0) {
        cout << "\n*** OUT OF MOVES ***\n";
        cout << "Final score: " << score << "   Target: " << LEVEL_TARGET[level] << "\n";
        return OUT_LOST;
    }
    return OUT_PLAYING;
}

// Play one level until it ends or the player quits.
int playLevel(int level, const char name[], int &finalScore) {
    int tileType[ROWS][COLS], tileRotation[ROWS][COLS];
    bool isPowered[ROWS][COLS];
    startLevel(level, tileType, tileRotation);

    int movesLeft = LEVEL_MOVES[level];
    int hintsLeft = LEVEL_HINTS[level];
    int score = 0, bestStage = 0, cascades = 0;
    char inputLine[LINE_SIZE];
    char words[MAX_TOKENS][TOKEN_SIZE];

    while (true) {
        int batteries = 0;
        findNetwork(tileType, tileRotation, isPowered, batteries);
        displayScreen(name, level, movesLeft, score, hintsLeft, tileType, tileRotation, isPowered);

        if (readLine(inputLine) == 2) continue;
        int wordCount = splitTokens(inputLine, words);
        if (wordCount == 0) {
            cout << "Type a command. HELP shows the list.\n";
            continue;
        }

        int result = runCommand(wordCount, words, tileType, tileRotation, hintsLeft);
        if (result == CMD_QUIT) {
            finalScore = score;
            return OUT_QUIT;
        }
        if (result != CMD_MOVED) continue;

        movesLeft--;
        int stages = resolveCascades(tileType, tileRotation, score);
        if (stages > bestStage) bestStage = stages;
        if (stages >= 2) cascades++;

        int levelResult = checkLevelEnd(level, movesLeft, score, bestStage, cascades);
        if (levelResult != OUT_PLAYING) {
            finalScore = score;
            return levelResult;
        }
    }
}

// Run the menus until the player exits.
void runMainMenu(const char name[], char highNames[][NAME_SIZE], int highScores[], int highLevels[], int &highCount) {
    int menuScreen = 0;
    while (true) {
        showMenu(menuScreen);
        int choice = readMenuChoice(0, 3);
        if (choice < 0) continue;

        if (menuScreen == 0) {
            if (choice == 0) return;
            if (choice == 1) menuScreen = 1;
            else if (choice == 2) showHowToPlay();
            else showHighScores(highNames, highScores, highLevels, highCount);
            continue;
        }

        if (choice == 0) {
            menuScreen = 0;
            continue;
        }
        int finalScore = 0;
        int levelResult = playLevel(choice - 1, name, finalScore);
        if (levelResult == OUT_WON) {
            addHighScore(highNames, highScores, highLevels, highCount, name, finalScore, choice);
            saveHighScores(highNames, highScores, highLevels, highCount);
            showHighScores(highNames, highScores, highLevels, highCount);
        }
        menuScreen = 0;
        cout << "\nBack to the main menu.\n";
    }
}
