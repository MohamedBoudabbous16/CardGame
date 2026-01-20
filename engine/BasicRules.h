//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef BASICRULES_H
#define BASICRULES_H

#include "Rules.h"
//implemente la classe abstraite Rules
class BasicRules : public Rules {
public:
    BasicRules() = default;

    bool isValid(const Game& game) const override;
    bool gameOver(const Game& game) const override;
    bool roundOver(const Game& game) const override;
    const Player& getNextPlayer(const Game& game) const override;
private:
    mutable int currentIndex_ = -1;//modifiable meme dans une methode cste
    //l'index du joueur
};



#endif //BASICRULES_H
