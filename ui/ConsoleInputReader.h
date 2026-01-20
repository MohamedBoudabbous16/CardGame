//
// Created by Mohamed Boudabbous on 2025-11-22.
//

#ifndef CONSOLEINPUTREADER_H
#define CONSOLEINPUTREADER_H

#include "InputReader.h"

class ConsoleInputReader : public InputReader {
public:
    ConsoleInputReader() = default;

    int askNumberOfPlayers() const override;
    std::string askPlayerName(int playerIndex) const override;
    Side askPlayerSide(int playerIndex) const override;
    Position askPosition() const override;
};



#endif //CONSOLEINPUTREADER_H
