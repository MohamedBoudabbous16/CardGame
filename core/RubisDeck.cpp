//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "RubisDeck.h"
#include "Types.h"

RubisDeck& RubisDeck::make_RubisDeck() {
    static RubisDeck instance;
    // instance est cerre une seule fois au premier appel
    //de make_CardDeck, reste en memoire jusqu'a la fin du programme
    //réutilisée à chauqe appel
    return instance;//un reference vers cette instance
}
//paquet de rubis : 3*1, 2*2, 1*3, 1*4
RubisDeck::RubisDeck() {
    // 3 rubis de valeur 1:
    for (int i=0; i<3; ++i) {
        deck_.push_back(new Rubis(1));
    }
    // 2 rubis de valeur 2:
    for (int i=0; i<2; ++i) {
        deck_.push_back(new Rubis(2));
    }
    // 1 rubis de valeur 3:
    deck_.push_back(new Rubis(3));
    // 1 rubis de valeur 4:
    deck_.push_back(new Rubis(4));
    shuffle();
}
