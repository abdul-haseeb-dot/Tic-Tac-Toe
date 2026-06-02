#include "ComputerPlayer.hpp"
#include "Utils.hpp"
#include "raylib.h"

ComputerPlayer::ComputerPlayer(char symbol) : Player(symbol) {}

static bool isCellEmpty(int row, int col)
{
    return board[row][col]!='X' && board[row][col]!='O';
}

static int evaluate(char symbol)
{
    if(isWinning(symbol)) return +10;
    if(isWinning(symbol=='X'?'O':'X')) return -10;
    return 0;
}

static int alphaBeta(char symbol, bool isMaximizing, int depth, int alpha, int beta)
{
    int score=evaluate(symbol);
    if(score==+10) return score-depth;
    if(score==-10) return score+depth;
    if(isDraw()) return 0;

    if(isMaximizing)
    {
        int best=-1000;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(isCellEmpty(i,j))
                {
                    char saved=board[i][j];
                    board[i][j]=symbol;
                    int val=alphaBeta(symbol,false,depth+1,alpha,beta);
                    board[i][j]=saved;
                    if(val>best) best=val;
                    if(val>alpha) alpha=val;
                    if(beta<=alpha) return best;
                }
            }
        }
        return best;
    }
    else
    {
        char opp=symbol=='X'?'O':'X';
        int best=+1000;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(isCellEmpty(i,j))
                {
                    char saved=board[i][j];
                    board[i][j]=opp;
                    int val=alphaBeta(symbol,true,depth+1,alpha,beta);
                    board[i][j]=saved;
                    if(val<best) best=val;
                    if(val<beta) beta=val;
                    if(beta<=alpha) return best;
                }
            }
        }
        return best;
    }
}

static void getBestMove(char symbol, int &bestRow, int &bestCol)
{
    int bestVal=-1000;
    bestRow=-1;
    bestCol=-1;
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(isCellEmpty(i,j))
            {
                char saved=board[i][j];
                board[i][j]=symbol;
                int val=alphaBeta(symbol,false,0,-1000,+1000);
                board[i][j]=saved;
                if(val>bestVal)
                {
                    bestVal=val;
                    bestRow=i;
                    bestCol=j;
                }
            }
        }
    }
}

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

    int row,col;
    getBestMove(symbol,row,col);
    if(row!=-1 && col!=-1)
    {
        board[row][col]=symbol;
        return true;
    }
    return false;
}
