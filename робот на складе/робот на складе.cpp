#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<string> board = {
    "#########",
    "#   .   #",
    "# $ # $ #",
    "#   @   #",
    "#   # . #",
    "# $ .   #",
    "#########"
};

vector<string> targets = {
    "#########",
    "#   .   #",
    "#   #   #",
    "#       #",
    "#   # . #",
    "#   .   #",
    "#########"
};

vector<vector<string>> history;

void drawBoard() {
  for (int row = 0; row < (int)board.size(); ++row) {
    for (int col = 0; col < (int)board[row].size(); ++col) {
      char symbol = board[row][col];
      bool isTarget = (targets[row][col] == '.');
      if (symbol == '@' && isTarget) symbol = '+';
      else if (symbol == '$' && isTarget) symbol = '*';
      else if (symbol == ' ' && isTarget) symbol = '.';
      cout << symbol;
    }
    cout << "\n";
  }
  cout << "Moves: " << history.size() << "\n";
}

void printControls() {
  cout << "Controls: w - up, s - down, a - left, d - right, u - undo, q - quit\n";
  cout << "Symbols: @ - robot, $ - box, . - target, * - box on target, + - robot on target, # - wall\n\n";
}

bool allBoxesOnTargets() {
  for (int row = 0; row < (int)board.size(); ++row)
    for (int col = 0; col < (int)board[row].size(); ++col)
      if (board[row][col] == '$' && targets[row][col] != '.')
        return false;
  return true;
}

void tryMoveRobot(int stepRow, int stepCol) {
  int robotRow = 0, robotCol = 0;
  for (int row = 0; row < (int)board.size(); ++row)
    for (int col = 0; col < (int)board[row].size(); ++col)
      if (board[row][col] == '@') {
        robotRow = row;
        robotCol = col;
      }

  int nextRow = robotRow + stepRow;
  int nextCol = robotCol + stepCol;
  char nextCell = board[nextRow][nextCol];
  vector<string> boardBeforeMove = board;

  if (nextCell == '#') return;

  if (nextCell == '$') {
    int boxRow = nextRow + stepRow;
    int boxCol = nextCol + stepCol;
    if (board[boxRow][boxCol] != ' ') return;
    board[boxRow][boxCol] = '$';
  }

  board[robotRow][robotCol] = ' ';
  board[nextRow][nextCol] = '@';
  history.push_back(boardBeforeMove);
}

void undoMove() {
  if (history.empty()) {
    cout << "Nothing to undo\n";
    return;
  }
  board = history.back();
  history.pop_back();
}

int main() {
  printControls();

  while (true) {
    drawBoard();
    bool isLevelComplete = allBoxesOnTargets();
    if (isLevelComplete)
      cout << "You win! Only u (undo) and q (quit) work now.\n";

    char command;
    cin >> command;

    if (command == 'q') break;
    else if (command == 'u') undoMove();
    else if (isLevelComplete) continue;
    else if (command == 'w') tryMoveRobot(-1, 0);
    else if (command == 's') tryMoveRobot(1, 0);
    else if (command == 'a') tryMoveRobot(0, -1);
    else if (command == 'd') tryMoveRobot(0, 1);
  }
}