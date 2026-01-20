//
// Created by Mohamed Boudabbous on 2025-11-18.
//
#include <algorithm>
#include "BasicRules.h"
#include "Game.h"
#include "Player.h"
#include "Card.h"
#include "Types.h"
#include <stdexcept>
#include "Exceptions.h"


/**
 *  Verifie si le coup courant est valide selon les regles de base.
 *
 * Une selection est valide si la carte courante forme une paire avec la carte precedente :
 *  meme animal OU
 *  meme couleur de fond.
 * Si previous ou current est nul, il s agit du premier coup donc il est automatiquement valide.
 *
 * @param game Etat courant du jeu.
 * @return true si le coup est valide, false sinon.
 */
bool BasicRules::isValid(const Game& game) const  {
    const Card* previous = game.getPreviousCard();
    const Card* current = game.getCurrentCard();
    if (previous == nullptr || current == nullptr) return true;
    FaceAnimal animPrev = static_cast<FaceAnimal>(*previous);
    FaceAnimal animCurr = static_cast<FaceAnimal>(*current);
    FaceBackground backgroundPrev = static_cast<FaceBackground>(*previous);
    FaceBackground backgroundCurr = static_cast<FaceBackground>(*current);
    return (animPrev == animCurr) || (backgroundPrev==backgroundCurr);
}

/**
 *
 * @param game
 * @return true si la prtie doit s'arreter, false sinon
 */
bool BasicRules::gameOver(const Game& game) const  {
    return game.getRound() >= 7; //verfier si >=
}

/**
 * Determine si la manche est terminee.
 * @param game
 * @return true si la manche doit s'arreter, false sinon
 */
bool BasicRules::roundOver(const Game& game) const  {
    const auto& players = game.getPlayers();
    // int count = 0;
    // for (const auto& p: players) {
    //     if (p.isActive()) {
    //         ++count;
    //     }
    //     if (count > 1) {
    //         return false;
    //     }
    // }
    // return true ;
    //usage de cout_if de la bibliotheque algorithm
    auto activeCount = std::count_if(
        players.begin(),
        players.end(),
        [](const Player& p) {
            return p.isActive();
        }
    );
    return activeCount <= 1;


}

/**
 * Retourne le prochain joueur actif selon l ordre du jeu.
 * saute automatiquement les joueurs inactifs
 * si indice invalide, recherche le premier joueur acitf
 * indice 0 retourne si aucun joueur actif trouve
 * @param game
 * @return ref vers prochain joueur actif
 */
const Player& BasicRules::getNextPlayer(const Game& game) const  {
    const auto& players = game.getPlayers();
    if (players.empty()) {
        throw NoPlayersInGame();
    }
    const int n = static_cast<int>(players.size());
    if (currentIndex_<0 || currentIndex_>=n) {
        for (int i =0 ; i<n; ++i) {
            if (players[i].isActive()) {
                currentIndex_ = i;
                return players[currentIndex_];
            }
        }
        currentIndex_=0;
        return players[currentIndex_];
    }
    int idx = (currentIndex_+1)%n;
    int start = idx;
    do {
        if (players[idx].isActive()) {
            currentIndex_ = idx;
            return players[currentIndex_];
        }
        idx = (idx + 1) % n;
    }while (idx !=start);
    return players[currentIndex_];
}