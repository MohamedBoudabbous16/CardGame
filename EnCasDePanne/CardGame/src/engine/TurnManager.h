//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef TURNMANAGER_H
#define TURNMANAGER_H

#include <vector>

class Player;
class TurnManager {
public:
    explicit TurnManager( std::vector<Player*>& players);
    Player& currentPlayer() const;//une methode de lecture mais
    //Player& est une reference non cste, on peut le modifier mais pas a l'interieur
    //de la logique de la fonction
    void advance();
    void eliminateCurrent();
    bool onlyOneActiveLeft() const;
    void markSkipNext();
    TurnManager& operator=(const TurnManager&) = delete;//interdire la copie
private:
    std::vector<Player*>& players_;//reference vers vecteur de pointeurs vers des Player
    int currentIndex_ = -1;
    bool skipNext_ = false;
    int nextActiveIndex( int start) const;

};



#endif //TURNMANAGER_H
