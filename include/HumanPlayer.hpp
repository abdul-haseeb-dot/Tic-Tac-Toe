#ifndef HUMANPLAYER_HPP
#define HUMANPLAYER_HPP

#include "Player.hpp"

class HumanPlayer : public Player
{
    public:
    HumanPlayer(char symbol);
    bool playMove() override;
};

#endif