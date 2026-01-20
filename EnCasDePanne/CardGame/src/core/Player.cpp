//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "Player.h"
#include <ostream>

/**
 *Fonctuion utilitaire statique
 * convertit l'enumeration Side en chaîne de caractères
 * @param side
 * @return nom textuel du cote ("top", "bottom", "left", "right")
 */
const char* Player::sideToString(Side side) {
    static const char* names[] = {"top", "bottom", "left", "right"};
    return names[static_cast<int>(side)];
}
Player::Player(const std::string& name, Side side): name_(name),
      side_(side),
      rubies_(0),
      active_(true),
      endOfGameMode_(false) {
    // name_ = name;
    // side_ = side;
    // rubies_ = 0;
    // active_ = true;
    // endOfGameMode_ = false;
}
//ou avec une liste d'initialisation:
// Player::Player(const std::string& name, Side side)
//     : name_(name),
//       side_(side),
//       rubies_(0),
//       active_(true),
//       endOfGameMode_(false)
// {
// }

/**
 *
 * @return le nom du joueur
 */
std::string Player::getName() const {
    return name_;
}

/**
 * modifie l'etat d'acitvite du joueur
 * @param active
 */
void Player::setActive(bool active) {
    active_ =active;
}
bool Player::isActive() const {
    return active_;
}

/**
 *
 * @return le nombre de rubis accumule par joeur
 */
int Player::getNRubies() const{
    return rubies_;
}

/**
 * ajoute des rubis au joeur
 * @param r
 */
void Player::addRubis(const Rubis& r)  {
    rubies_ += static_cast<int>(r);
}
void Player::setDisplayMode(bool endOfGame) {
    endOfGameMode_= endOfGame;
}
Side Player::getSide() const {
    return side_;
}
void Player::setSide(Side side) {
    side_  = side;
}

/**
 * Surcharge de l'operateur de sortie
 *
 * @param os flux de sortie
 * @param player joueur a afficher
 * @return flux de sortie
 */
std::ostream& operator<<(std::ostream& os, const Player& player) {
    if (!player.endOfGameMode_) {
        os << player.getName() << ": "
           << Player::sideToString(player.getSide())
           << " (" << (player.isActive() ? "active" : "inactive") << ")";
    } else {
        // Exemple demandé : "Joe Remember Doe: 3 rubis"
        os << player.getName() << ": "
           << player.getNRubies() << " rubis";
    }
    return os;
}
