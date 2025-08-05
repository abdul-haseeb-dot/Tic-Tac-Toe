#include "Grid.hpp"
#include "Utils.hpp"
#include<cstdio>

Grid::Grid()
{
    x=LoadTexture("assets/x.png");
    o=LoadTexture("assets/o.png");
}

Grid::~Grid()
{
    UnloadTexture(x);
    UnloadTexture(o);
}

void Grid::drawLines()
{
    float thickness=4;
    float horizontalStartGap=(SCREEN_WIDTH-GRID_DIMENSIONS)/2;
    float endY=SCREEN_WIDTH-VERTICAL_END_GAP;

    for(int i=1;i<=2;i++)
    {
        DrawLineEx(Vector2{START_X+SINGLE_CELL_DIMENSION*i,START_Y},Vector2{horizontalStartGap+SINGLE_CELL_DIMENSION*i,endY},thickness,WHITE);
        DrawLineEx(Vector2{START_X,START_Y+SINGLE_CELL_DIMENSION*i},Vector2{SCREEN_WIDTH-horizontalStartGap,START_Y+SINGLE_CELL_DIMENSION*i},thickness,WHITE);
    }
}

void Grid::drawSymbols()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            float posX=START_X+SINGLE_CELL_DIMENSION*j;
            float posY=START_Y+SINGLE_CELL_DIMENSION*i;
            if(board[i][j]=='X') DrawTexture(x,posX,posY,WHITE);
            if(board[i][j]=='O') DrawTexture(o,posX,posY,WHITE);
        }
    }
}

void Grid::display()
{
    drawLines();
    drawSymbols();
}

void Grid::drawScores(int circle,int cross)
{
    float ogImageSize=SINGLE_CELL_DIMENSION;
    float targetedImageSize=110;
    float scale=targetedImageSize/ogImageSize;
    int fontSize=70;

    char circleScore[5];
    sprintf(circleScore,": %02d",circle);
    DrawTextureEx(o,Vector2{10,10},0,scale,WHITE);
    DrawText(circleScore,120,10+60-fontSize/2,fontSize,WHITE);

    char crossScore[5];
    sprintf(crossScore,": %02d",cross);
    DrawTextureEx(x,Vector2{460,10},0,scale,WHITE);
    DrawText(crossScore,460+targetedImageSize,10+60-fontSize/2,fontSize,WHITE);
}