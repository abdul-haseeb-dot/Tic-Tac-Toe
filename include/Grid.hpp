#ifndef GRID_HPP
#define GRID_HPP

#include "raylib.h"

class Grid
{
    private:
    Texture2D x,o;
    void drawLines();
    void drawSymbols();

    public:
    Grid();
    ~Grid();
    void display();
    void drawScores(int circle,int cross);
};

#endif