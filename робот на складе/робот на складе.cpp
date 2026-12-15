#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<string> board = {
    "#########",
    "#   .   #",
    "# $ # $ #",
    "#   @   #",
    "# . # . #",
    "# $     #",
    "#########"
};

vector<string> targets;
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

int main() {
  prepareLevel();
  drawBoard();
}