// Created by Mohamed Boudabbous on 2025-11-25.
//

#ifndef CARDEFFECTCONTEXT_H
#define CARDEFFECTCONTEXT_H

#include "Types.h"
#include "Position.h"

class Game;
class Board;
class TurnManager;

/**
 * Contexte passe aux effets de cartes en mode regles expert.
 *
 * Il donne acces :
 *  a l'etat du jeu (Game),
 *  au plateau (Board),
 *  au gestionnaire de tours (TurnManager),
 *  a la position de la carte revelee,
 *  et a quelques flags pour les effets
 */
class CardEffectContext {
public:
    CardEffectContext(Game& game, TurnManager& turnManager);

    // Acces au jeu et au plateau
    Game& game();
    const Game& game() const;
    Board& board();
    const Board& board() const;
    TurnManager& turnManager();
    const TurnManager& turnManager() const;

    // Carte courante, celle qui vient d'être revelee

    void setCurrentPosition(const Position& pos);
    bool hasCurrentPosition() const;
    const Position& currentPosition() const;

    // Effet "Crab" : le joueur doit rejouer
    void setMustReplay(bool value);
    bool mustReplay() const;

    //Effet "Walrus" : position interdite pour le prochain joueur
    void forbidPosition(const Position& pos);
    bool hasForbiddenPosition() const;
    const Position& forbiddenPosition() const;
    void clearForbiddenPosition();

private:
    Game& game_;
    TurnManager& turnManager_;
    bool hasCurrentPos_ = false;
    Position currentPos_{Letter::A, Number::One};// valeur par défaut
    bool mustReplay_ = false;
    bool hasForbiddenPos_ = false;
    Position forbiddenPos_{Letter::A, Number::One}; // valeur par défaut
};

#endif // CARDEFFECTCONTEXT_H
