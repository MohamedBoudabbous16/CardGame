//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
//la postion (lettre/numero) est invalide
class OutOfRange: public std::exception {
public:
    OutOfRange(){}
    const char* what() const noexcept override{
        return "Board position is out of range";
    }
};


class NoMoreCards: public std::exception {
public:
    NoMoreCards(){}
    const char* what() const noexcept override{
        return "No more cards available in the deck";
    }
};

class NoPlayerForSide : public std::exception {
public:
    NoPlayerForSide(){}
    const char* what() const noexcept override {
        return "No player found for the requested side.";
    }
};

class NoPlayersInGame : public std::exception {
public:
    NoPlayersInGame(){}
    const char* what() const noexcept override {
        return "BasicRules::getNextPlayer: no players in game";
    }
};

#endif //EXCEPTIONS_H
//note: le cpp e est vide