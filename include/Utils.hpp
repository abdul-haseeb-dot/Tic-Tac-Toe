#ifndef UTILS_HPP
#define UTILS_HPP

extern const int SCREEN_WIDTH;
extern const int SCREEN_HEIGHT;
extern const float SINGLE_CELL_DIMENSION;
extern const float GRID_DIMENSIONS;
extern const float HORIZONTAL_START_GAP;
extern const float VERTICAL_END_GAP;
extern const float START_Y;
extern const float START_X;

extern char board[3][3];

void InitializeBoard();
bool isWinning(char symbol);
void drawWinningLine(char symbol);
bool isDraw();

#endif