#include<vector>
#include<cstdio>
#include<cstdlib>
#include<ctime>
#include "raylib.h"
#include "Utils.hpp"
#include "Player.hpp"
#include "HumanPlayer.hpp"
#include "ComputerPlayer.hpp"
#include "Button.hpp"
#include "Grid.hpp"

int main()
{
    InitializeBoard();
    srand(time(0));

    InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT,"Tic Tac Toe");
    SetTargetFPS(60);
    Grid grid;

    std::vector<Button> buttons;
    buttons.push_back(Button("SINGLE PLAYER",RED,330,500,70));
    buttons.push_back(Button("DOUBLE PLAYER",DARKBLUE,450,500,70));

    Player* player1=nullptr;
    Player* player2=nullptr;
    char player1display[20];
    char player2display[20];
    char resultMessage[20];

    bool roundInProgress=true;
    bool modeChosen=false;
    bool showGameOver=false;

    static bool isPlayer1Turn;
    static bool shouldRandomizeTurn=true;

    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        
        if(!modeChosen)
        {
            char heading[]="TIC TAC TOE";
            int headingSize=85;
            DrawText(heading,(SCREEN_WIDTH-MeasureText(heading,headingSize))/2,120,headingSize,WHITE);

            char prompt[]="CHOOSE A MODE TO PLAY:";
            int promptSize=36;
            DrawText(prompt,(SCREEN_WIDTH-MeasureText(prompt,promptSize))/2,230,promptSize,WHITE);

            for(auto &button:buttons)
            {
                button.drawButton();
                if(button.isButtonClicked())
                {
                    modeChosen=true;
                    if(button.getLabel()=="DOUBLE PLAYER")
                    {
                        player1=new HumanPlayer('O');
                        player2=new HumanPlayer('X');
                        sprintf(player1display,"Player O's Turn");
                        sprintf(player2display,"Player X's Turn");

                    }
                    else
                    {
                        player1=new HumanPlayer('O');
                        player2=new ComputerPlayer('X');
                        sprintf(player1display,"Player's Turn");
                        sprintf(player2display,"Computer's Turn");
                    }
                }
            }
        }
        else if(showGameOver)
        {
            ClearBackground({225,225,140,255});
            char over[]="GAME OVER";
            DrawText(over,(SCREEN_WIDTH-MeasureText(over,85))/2,200,85,WHITE);
            const char* winner=(player1->getScore()==5?"O WINS":"X WINS");
            DrawText(winner,(SCREEN_WIDTH-MeasureText(winner,65))/2,310,65,{255,255,0,255});
            char exit[]="CLICK ANYWHERE TO EXIT";
            DrawText(exit,(SCREEN_WIDTH-MeasureText(exit,45))/2,400,45,WHITE);
            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                break;
            }
        }
        else
        {
            grid.display();
            grid.drawScores(player1->getScore(),player2->getScore());

            if(roundInProgress)
            {
                if(shouldRandomizeTurn)
                {
                    isPlayer1Turn=rand()%2;
                    shouldRandomizeTurn=false;
                }
                
                Player* currentPlayer=isPlayer1Turn?player1:player2;
                char* currentDisplay=isPlayer1Turn?player1display:player2display;
                
                DrawText(currentDisplay,(SCREEN_WIDTH-MeasureText(currentDisplay,55))/2,141,55,WHITE);
                
                if(currentPlayer->playMove())
                {
                    if(isWinning(currentPlayer->getToken()))
                    {
                        currentPlayer->increaseScore();
                        sprintf(resultMessage,"%c WINS",currentPlayer->getToken());
                        roundInProgress=false;
                    }
                    else if(isDraw())
                    {
                        sprintf(resultMessage,"DRAW");
                        roundInProgress=false;
                    }
                    else
                    {
                        isPlayer1Turn=!isPlayer1Turn;
                    }
                }
            }
            else
            {
                DrawText(resultMessage,(SCREEN_WIDTH-MeasureText(resultMessage,55))/2,115,55,{152,255,152,255});
                char prompt[]="CLICK ANYWHERE TO CONTINUE";
                DrawText(prompt,(SCREEN_WIDTH-MeasureText(prompt,25))/2,175,25,WHITE);
                char s=isWinning('X')?'X':'O';
                drawWinningLine(s);
                if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    if(player1->getScore()==5 || player2->getScore()==5)
                        showGameOver=true;
                    else
                    {
                        InitializeBoard();
                        roundInProgress=true;
                        shouldRandomizeTurn=true;
                    }
                }
            }
        }
        EndDrawing();
    }

    CloseWindow();
    delete player1;
    delete player2;
    return 0;
}