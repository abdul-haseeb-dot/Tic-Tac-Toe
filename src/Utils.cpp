#include "Utils.hpp"
#include "raylib.h"

const int SCREEN_WIDTH=700;
const int SCREEN_HEIGHT=700;
const float SINGLE_CELL_DIMENSION=145;
const float GRID_DIMENSIONS=SINGLE_CELL_DIMENSION*3;
const float HORIZONTAL_START_GAP=(SCREEN_WIDTH-GRID_DIMENSIONS)/2;
const float VERTICAL_END_GAP=40;
const float START_Y=SCREEN_HEIGHT-VERTICAL_END_GAP-GRID_DIMENSIONS;
const float START_X=(SCREEN_WIDTH-GRID_DIMENSIONS)/2;

char board[3][3];

void InitializeBoard()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            board[i][j]=i*3+j;
        }
    }
}

bool isWinning(char symbol)
{
    if((board[0][0]==symbol && board[1][1]==symbol && board[2][2]==symbol) || (board[0][2]==symbol && board[1][1]==symbol && board[2][0]==symbol))
        return true;

    for(int i=0;i<3;i++)
    {
        if((board[i][0]==symbol && board[i][1]==symbol && board[i][2]==symbol) || (board[0][i]==symbol && board[1][i]==symbol && board[2][i]==symbol)) return true;
    }
    return false;
}

void drawWinningLine(char symbol)
{
    float thickness=7;
    Color lineColor=WHITE;

    if(board[0][0]==symbol && board[1][1]==symbol && board[2][2]==symbol)
    {
        DrawLineEx({START_X,START_Y},{SCREEN_WIDTH-HORIZONTAL_START_GAP,SCREEN_HEIGHT-VERTICAL_END_GAP},thickness,lineColor);
        return;
    }
    if(board[0][2]==symbol && board[1][1]==symbol && board[2][0]==symbol)
    {
        DrawLineEx({SCREEN_WIDTH-HORIZONTAL_START_GAP,START_Y},{START_X,SCREEN_HEIGHT-VERTICAL_END_GAP},thickness,lineColor);
        return;
    }

    for(int i=0;i<3;i++)
    {
        if(board[i][0]==symbol && board[i][1]==symbol && board[i][2]==symbol)
        {
            DrawLineEx({START_X,START_Y+SINGLE_CELL_DIMENSION*i+SINGLE_CELL_DIMENSION/2},{SCREEN_WIDTH-HORIZONTAL_START_GAP,START_Y+SINGLE_CELL_DIMENSION*i+SINGLE_CELL_DIMENSION/2},thickness,lineColor);
            return;
        }
        if(board[0][i]==symbol && board[1][i]==symbol && board[2][i]==symbol)
        {
            DrawLineEx({START_X+SINGLE_CELL_DIMENSION*i+SINGLE_CELL_DIMENSION/2,START_Y},{START_X+SINGLE_CELL_DIMENSION*i+SINGLE_CELL_DIMENSION/2,SCREEN_HEIGHT-VERTICAL_END_GAP},thickness,lineColor);
            return;
        }
    }
}

bool isDraw()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O') return false;
        }
    }
    return !isWinning('X') && !isWinning('O');
}