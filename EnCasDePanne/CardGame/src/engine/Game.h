//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef GAME_H
#define GAME_H

#include <vector>
#include <iosfwd>

#include "Board.h"
#include "Player.h"
#include "Types.h"
class Rules;
class Game {
public:
    Game() = default;
    int getRound() const;
    void addPlayer(const Player& player);
    Player& getPlayer(Side side);
    const Player& getPlayer(Side side) const;
    const Card* getPreviousCard() const;
    const Card* getCurrentCard() const;
    void setCurrentCard(const Card* card);
    Card* getCard(const Letter& row, const Number& col);
    void setCard(const Letter& row, const Number& col, Card* card);
    Board& getBoard() {
        return board_;
    }
    const Board& getBoard() const {
        return board_;
    }
    std::vector<Player>& getPlayers() {
        return players_;
    }
    const std::vector<Player>& getPlayers() const {
        return players_;
    }
    void setRules(Rules* rules) {
        rules_ = rules;
    }
    Rules* getRules() const {
        return rules_;
    }
    void nextRound();
    friend std::ostream& operator<<(std::ostream& os, const Game& game);
    Game(const Game&) = delete; //interdire la copie
    Game& operator=(const Game&) = delete;//interdire l'affectation
private:
    Board board_;
    std::vector<Player> players_;
    int round_ = 0;
    const Card* previousCard_ = nullptr;
    const Card* currentCard_  = nullptr;
    Rules* rules_ = nullptr;

};



#endif //GAME_H
