#include "ComputerPlayer.hpp"
#include "Utils.hpp"
#include "raylib.h"

ComputerPlayer::ComputerPlayer(char symbol) : Player(symbol) {}

bool ComputerPlayer::playMove()
{
    static double moveStartTime=0;
    static bool waiting=true;

    if(waiting)
    {
        moveStartTime=GetTime();
        waiting=false;
        return false;
    }

    if(GetTime()-moveStartTime<0.5)
    {
        return false;
    }

    waiting=true;

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O')
            {
                char temp=board[i][j];
                board[i][j]=symbol;
                if(isWinning(symbol)) return true;
                else board[i][j]=temp;
            }
        }
    }

    char oppSymbol=symbol=='X'?'O':'X';
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O')
            {
                char temp=board[i][j];
                board[i][j]=oppSymbol;
                if(isWinning(oppSymbol)) {board[i][j]=symbol; return true;}
                else board[i][j]=temp;
            }
        }
    }

    if(board[1][1]!='X' && board[1][1]!='O')
    {
        board[1][1]=symbol;
        return true;
    }

    int corners[4][2]={{0,0},{0,2},{2,0},{2,2}};
    for(int k=0;k<4;k++)
    {
        int i=corners[k][0];
        int j=corners[k][1];
        if(board[i][j]!='X' && board[i][j]!='O')
        {
            board[i][j]=symbol;
            return true;
        }
    }

    int sides[4][2]={{0,1},{1,0},{1,2},{2,1}};
    for(int k=0;k<4;k++)
    {
        int i=sides[k][0];
        int j=sides[k][1];
        if(board[i][j]!='X' && board[i][j]!='O')
        {
            board[i][j]=symbol;
            return true;
        }
    }
    return false;
}