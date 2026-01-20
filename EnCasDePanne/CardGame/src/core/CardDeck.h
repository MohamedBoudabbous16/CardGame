//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef CARDDECK_H
#define CARDDECK_H

#include "DeckFactory.h"
#include "Card.h"
#include "Identifiable.h"

//paquet de cartes memoires
class CardDeck: public DeckFactory<Card>, public Identifiable{
public:
    static CardDeck& make_CardDeck();//Singleton
    CardDeck(const CardDeck&) = delete;//on interdit le constructeur de copie
    CardDeck& operator = (const CardDeck& ) = delete;// on iterdit l'operateur d'affectation
    // Implementation de Identifiable
    std::string id() const override {
        return "CardDeck";
    }
private:
        CardDeck();
};



#endif //CARDDECK_H
