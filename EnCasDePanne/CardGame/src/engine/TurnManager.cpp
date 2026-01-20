//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "TurnManager.h"
#include "Exceptions.h"
#include "Player.h"
#include <algorithm>

/**
 *Initialise le gestionnaire de tours avec une liste de joueurs.
 *Il choisit un index de depart pour le tour:
 *si vecteur vide currentIndex_ reste -1
 *sinon celui du prmier joueur actif
 * @param players Référence vers le vecteur de pointeurs sur les joueurs
 */
TurnManager::TurnManager( std::vector<Player*>& players)
    : players_(players)
{
    currentIndex_ = -1;
    if (players_.empty()) { //emptyvient de vector
        return;
    }
    //chosir le prmier joueur actif comme point de depart:
    for (int i = 0 ; i < static_cast<int>(players_.size()) ; ++i){
        if (players_[i]->isActive()) { // ou *players_[i]).isActive()
            currentIndex_ = i;
            break;
        }
    }
    //aucun jouer actif: on pinte sur 0
    if (currentIndex_ == -1) { //empty vient de vector
        currentIndex_ = 0;
    }

}

/**
 *
 * @return le joueur courant
 */
Player& TurnManager::currentPlayer() const {

    if (players_.empty()) {
        throw NoPlayersInGame();
    }
    int  n = static_cast<int>(players_.size());
    int idx = currentIndex_;
    //securite, mais si tout se passe comme prevu currentIndex_ est valide :
    if (idx <0 || idx>=n) {
        idx = 0;
    }
    //if (players_[idx]->isActive() || idx == 0) {
        return *players_[idx];//retourne une reference players
   // }
}

/**
 * passe au prochain joueur actif
 * @param void
 * @return void
 */
void TurnManager::advance() {
    if (players_.empty()) {
        throw NoPlayersInGame();
    }
    if (onlyOneActiveLeft()) {
        //on ne change pas de joueur
        return;
    }
    //securite, mais si tout se passe comme prevu currentIndex_ est vaslide :
    int idx = nextActiveIndex(currentIndex_);

    if (idx == -1) {
        //round termine
        return;
    }
    if (skipNext_) {
        int idx2 = nextActiveIndex(idx);
        if (idx2 != -1) {
            idx = idx2;
        }
        skipNext_ = false;
    }
    currentIndex_ = idx;
}

/**
 * elimine le joueur courant de la mache et avance
 * au prochain joueur actif s'il en reste
 *  @param void
 * @return void
 */
void TurnManager::eliminateCurrent() {
    if (players_.empty()) {
        throw NoPlayersInGame();
    }
    Player& p = currentPlayer();
    p.setActive(false);
    if (!onlyOneActiveLeft()) {
        advance();
    }
}

/**
 *Vrai s’il reste 0 ou 1 joueur actif
 * @return boolean
 */
bool TurnManager::onlyOneActiveLeft() const {
    //int active_count = 0;
    // for (const auto *p : players_) {
    //     if (p->isActive()) {
    //         ++active_count;
    //     }
    //     if (active_count >1) {
    //         return false;
    //     }
    // }
    // //j'ajoute la condition pour plus de securite:
    // return active_count == 0 || active_count == 1 ;
    //usage de la bibliotheque algorithm
    auto activeCount = std::count_if(
        players_.begin(),
        players_.end(),
        [](const Player* p) {
            return p != nullptr && p->isActive();
        }
    );

    return activeCount <= 1;
}

/**
 * règles expertes : le prochain joueur sera sauté
 *  @param void
 * @return void
 */
void TurnManager::markSkipNext() {
    skipNext_ = true;
}

/**
 * @param start
 * @return index du prochain joueur actif apres start ou -1 di aucun toruve
 */
int TurnManager::nextActiveIndex(int start) const {
    if (players_.empty()) {
        throw NoPlayersInGame();
    }
    int  n = static_cast<int>(players_.size());
    int idx = (start + 1 + n )%n;//%n permet de passer a 0 si on depasse n-1
    //exemple pour cette formule : si start = 1, n=4    idx donne 2
    //si start = 2, n=4    idx donne 0
    int first = idx;
    do {
        if (players_[idx]->isActive()) {
            return idx;
        }
        idx = (idx+1)%n;
    }while (idx!=first);
    //aucun joueur actif trouve:
    return -1;
}
