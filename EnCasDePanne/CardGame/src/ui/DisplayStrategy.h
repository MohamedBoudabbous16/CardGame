//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef DISPLAYSTRATEGY_H
#define DISPLAYSTRATEGY_H


class Game;
class DisplayStrategy {
public:
    virtual ~DisplayStrategy() = default;
    ////Affiche le jeu (plateau + joueurs)
    virtual void print(const Game& game) const = 0;
};
#endif //DISPLAYSTRATEGY_H
