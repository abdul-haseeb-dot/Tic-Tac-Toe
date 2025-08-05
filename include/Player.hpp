#ifndef PLAYER_HPP
#define PLAYER_HPP

class Player
{
    protected:
    int score;
    char symbol;

    public:
    Player(char symbol);
    virtual ~Player()=default;
    virtual bool playMove()=0;
    void increaseScore();
    int getScore() const;
    char getToken() const;
};

#endif