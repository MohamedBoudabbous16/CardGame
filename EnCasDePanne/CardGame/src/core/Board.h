//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <string>
#include <iosfwd>
#include "Types.h"
#include "Card.h"
#include "Exceptions.h"

struct Cell {
    Card* card = nullptr;
    bool faceUp = false;
};
class Board {
public:
    Board();
    bool isFaceUp(const Letter& row, const Number& col) const;
    bool turnFaceUp(const Letter& row, const Number& col);
    bool turnFaceDown(const Letter& row, const Number& col);
    Card* getCard(const Letter& row , const Number& col);
    const Card* getCard(const Letter& row , const Number& col) const; //surcharge
    void setCard( const Letter& row, const Number& col, Card* card) ;
    void allFacesDown();
    friend std::ostream& operator<<(std::ostream& os, const Board& board);
    Board& operator=(const Board&) = delete;//interdire l'affectation
    Board (const Board&) = delete;//interdire la copie

private:
    Cell grid_[5][5];
    std::array<std::string,19> displayLines_;
    static void toIndices( const Letter& row, const Number& col, int& OutRow, int& OutCol);
    void updateDisplay();
};



#endif //BOARD_H
