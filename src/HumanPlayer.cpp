#include "HumanPlayer.hpp"
#include "Utils.hpp"
#include "raylib.h"

HumanPlayer::HumanPlayer(char symbol) : Player(symbol) {}

bool HumanPlayer::playMove()
{
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        Vector2 mouse=GetMousePosition();
        if(mouse.x>START_X && mouse.x<(SCREEN_WIDTH-START_X) && mouse.y>START_Y && mouse.y<(SCREEN_WIDTH-VERTICAL_END_GAP))
        {
            int col=(mouse.x-START_X)/SINGLE_CELL_DIMENSION;
            int row=(mouse.y-START_Y)/SINGLE_CELL_DIMENSION;
            if(board[row][col]!='X' && board[row][col]!='O')
            {
                board[row][col]=symbol;
                return true;
            }
        }
    }
    return false;
}