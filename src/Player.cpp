#include "Player.hpp"

Player::Player(char symbol) : score(0),symbol(symbol) {}

void Player::increaseScore() 
{
    score++;
}

int Player::getScore() const 
{
    return score;
}

char Player::getToken() const 
{
    return symbol;
}