//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef ROUNDMANAGER_H
#define ROUNDMANAGER_H

class Game;
class RubisDeck;
class Player;

class RoundManager {
public:
    RoundManager(Game& game, RubisDeck& rubisDeck);

    void resetForNewRound();
    void revealInitialCardsForPlayers();
    Player* findRoundWinner();
    void giveRubiesToWinner(Player* winner);
    RoundManager& operator=(const RoundManager&) = delete;// interdire l'affectation
    RoundManager(const RoundManager&) = delete;//interdire la copie

private:
    Game& game_;
    RubisDeck& rubisDeck_;
};

#endif //ROUNDMANAGER_H
