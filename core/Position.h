//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef POSITION_H
#define POSITION_H

#include <string>
#include "Types.h"

class Position {
public:
    Position(Letter letter,Number number) {
        letter_ =letter;
        number_ =number;
    }

    //getters:
    Letter letter() const {
        return letter_;
    }
    Number number() const {
        return number_;
    }

    int rowIndex() const{
        return letterToIndex(letter_);;//static_cast<int>(letter_);
        // A->0, B->1,
    }
    int colIndex() const {
        return numberToIndex(number_);//static_cast<int>(number_)-1;
        // One->1 ->0, Two->2 -> 1
    }
    std::string toString() const {
        char cLetter = static_cast<char>('A' + rowIndex()); // 0->'A', 1->'B', ...
        char cNumber = static_cast<char>('1' + colIndex()); // 0->'1', 1->'2', ...
        std::string s;
        s += cLetter;
        s += cNumber;
        return s;
    }
    bool operator==(const Position& other) const {
        return letter_ == other.letter_ && number_ == other.number_;
    }
private:
    Letter letter_;
    Number number_;

};



#endif //POSITION_H
//note: le cpp est vide