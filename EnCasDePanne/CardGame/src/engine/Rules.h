//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef RULES_H
#define RULES_H

class Game;
class Player;
//classe virtuelle  (abstraite Rules)
class Rules {
public:
    virtual ~Rules() = default;
    virtual bool isValid(const Game& game) const = 0;
    virtual bool gameOver(const Game& game) const = 0;
    virtual bool roundOver(const Game& game) const = 0;
    virtual const Player& getNextPlayer(const Game& game) const =0;

};

#endif //RULES_H
// so cpp est vide