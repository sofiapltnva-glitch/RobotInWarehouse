#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct GameState {
  vector<string> board;
  int robotRow;
  int robotCol;
  int moveCount;
};

vector<string> board = {
    "#########",
    "#   .   #",
    "# $ # $ #",
    "#   @   #",
    "#   # . #",
    "# $ .   #",
    "#########"
};

vector<string> targets;
vector<GameState> history;
int robotRow, robotCol;
int moveCount = 0;

void prepareLevel() {
  targets = board;
  for (int row = 0; row < (int)board.size(); ++row) {
    for (int col = 0; col < (int)board[row].size(); ++col) {
      targets[row][col] = (board[row][col] == '.') ? '.' : ' ';
      if (board[row][col] == '.') board[row][col] = ' ';
      if (board[row][col] == '@') {
        robotRow = row;
        robotCol = col;
        board[row][col] = ' ';
      }
    }
  }
}

void drawBoard() {
  for (int row = 0; row < (int)board.size(); ++row) {
    for (int col = 0; col < (int)board[row].size(); ++col) {
      bool isTarget = (targets[row][col] == '.');
      char symbol = board[row][col];
      if (row == robotRow && col == robotCol)
        symbol = isTarget ? '+' : '@';
      else if (symbol == '$')
        symbol = isTarget ? '*' : '$';
      else if (isTarget)
        symbol = '.';
      cout << symbol;
    }
    cout << "\n";
  }
  cout << "Moves: " << moveCount << "\n";
}

void printControls() {
  cout << "Controls:\n";
  cout << "  w - up\n";
  cout << "  s - down\n";
  cout << "  a - left\n";
  cout << "  d - right\n";
  cout << "  u - undo\n";
  cout << "  q - quit\n";
  cout << "Symbols:\n";
  cout << "  @ robot, $ box, . target\n";
  cout << "  * box on target, + robot on target, # wall\n\n";
}

bool allBoxesOnTargets() {
  for (int row = 0; row < (int)board.size(); ++row)
    for (int col = 0; col < (int)board[row].size(); ++col)
      if (board[row][col] == '$' && targets[row][col] != '.')
        return false;
  return true;
}

void tryMoveRobot(int stepRow, int stepCol) {
  int nextRow = robotRow + stepRow;
  int nextCol = robotCol + stepCol;
  GameState stateBeforeMove = { board, robotRow, robotCol, moveCount };

  if (board[nextRow][nextCol] == '#') return;

  if (board[nextRow][nextCol] == '$') {
    int boxNewRow = nextRow + stepRow;
    int boxNewCol = nextCol + stepCol;
    if (board[boxNewRow][boxNewCol] != ' ') return;

    board[boxNewRow][boxNewCol] = '$';
    board[nextRow][nextCol] = ' ';
  }

  robotRow = nextRow;
  robotCol = nextCol;
  ++moveCount;
  history.push_back(stateBeforeMove);
}

void undoMove() {
  if (history.empty()) {
    cout << "Nothing to undo\n";
    return;
  }
  GameState previousState = history.back();
  history.pop_back();
  board = previousState.board;
  robotRow = previousState.robotRow;
  robotCol = previousState.robotCol;
  moveCount = previousState.moveCount;
}

int main() {
  prepareLevel();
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
