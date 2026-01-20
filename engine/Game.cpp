//
// Created by Mohamed Boudabbous on 2025-11-18.
//


#include "Game.h"
#include "Rules.h"
#include "Exceptions.h"
#include <ostream>
#include <stdexcept>


int Game::getRound() const {
    return round_;
}

void Game::addPlayer(const Player& player) {
    players_.push_back(player);
}

Player& Game::getPlayer(Side side) {
    for (auto&p :players_) {
        if (p.getSide() == side) {
            return p;
        }
    }
    throw  NoPlayerForSide();
}
const Player& Game::getPlayer(Side side) const {
    for (auto&p :players_) {
        if (p.getSide() == side) {
            return p;
        }
    }
    throw  NoPlayerForSide();
}

const Card* Game::getPreviousCard() const {
    return previousCard_;
}

const Card* Game::getCurrentCard() const {
    return currentCard_;
}

void Game::setCurrentCard(const Card* card) {
    previousCard_ = currentCard_;
    currentCard_ = card;
}
Card* Game::getCard(const Letter& row, const Number& col) {
    return board_.getCard(row,col);

}
void Game::setCard(const Letter& row, const Number& col, Card* card) {
    board_.setCard(row, col, card);
}
void Game::nextRound() {
    ++round_;
}

std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << game.board_ << "\n";
    for (const auto& player: game.players_) {
        os << player << '\n';
    }
    return os;
}