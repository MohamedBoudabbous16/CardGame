//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <vector>
#include <algorithm>
#include <cstddef>
//patron de la classe pour paquet generique
//une classe générique qui marche pour n’importe quel type C
//dans le projet C est Card pour CardDeck
//Rubis pour RubisDeck
//donc:
//  DeckFactory<Card> = fabrique/paquet de Card
// et DeckFactory<Rubis> = fabrique/paquet de Rubis.
template <typename C>
class DeckFactory {
public:
    /** melange les elements du vecteur au hasard
     * on remet la pioche au debut du paquet
     */
    void shuffle() {

        std::random_shuffle(deck_.begin(), deck_.end());
        index_=0;
    }

    C* getNext(){
        if (index_>= deck_.size()) {
            return nullptr;
        }
        return deck_[index_++];
    }
    bool isEmpty() const {
        return index_>=deck_.size();
    }

protected://visble uniquement par les classes derives
    DeckFactory() = default;//constructeur par defaut vide
    ~DeckFactory() {
        for (C* ptr : deck_) {
            delete ptr;
        }
    }
    std::vector<C*> deck_;//le paquet
    std::size_t index_=0;//position courante de pioche


};
//note: le cpp de cette classe est vide



#endif //DECKFACTORY_H
