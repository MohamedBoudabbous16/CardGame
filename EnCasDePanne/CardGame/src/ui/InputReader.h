//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef INPUTREADER_H
#define INPUTREADER_H

#include <string>
#include "Types.h"
#include "Position.h"

class InputReader {
public:
    virtual ~InputReader() = default;
    // demande  nombre de joueurs (2 à 4)
    virtual int askNumberOfPlayers() const=0;
    //demande le nom du joueur i
    virtual std::string askPlayerName(int playerIndex) const =0;
    //demande le cote du joeur i (top/bottom/left/right)
    virtual Side askPlayerSide(int playerIndex) const = 0;
    virtual Position askPosition() const = 0;
};



#endif //INPUTREADER_H
