//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "NormalDisplay.h"
#include "Game.h"
#include <iostream>


NormalDisplay::NormalDisplay(std::ostream& os)
    : out_(os)
{
}
void NormalDisplay::print(const Game& game) const {
    //std::cout << game;
    out_ << game;
}