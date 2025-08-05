#ifndef COMPUTERPLAYER_HPP
#define COMPUTERPLAYER_HPP

#include "Player.hpp"

class ComputerPlayer : public Player
{
    public:
    ComputerPlayer(char symbol);
    bool playMove() override;
};

#endif