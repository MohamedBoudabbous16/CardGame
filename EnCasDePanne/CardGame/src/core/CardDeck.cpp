//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "CardDeck.h"
#include "Types.h"

CardDeck& CardDeck::make_CardDeck() {
    static CardDeck instance;
    // instance est cree une seule fois au premier appel
    //de make_CardDeck, reste en memoire jusqu'a la fin du programme
    //réutilisée à chauqe appel
    return instance;//un reference vers cette instance
}

CardDeck::CardDeck() {
    //construction de 25 cartes
    //// FaceAnimal :  Crab, Penguin, Octopus, Turtle, Walrus -> indices 0..4
    // FaceBackground : Red, Green, Purple, Blue, Yellow ->indices 0..4

    for (int a = 0; a<5;++a) {
        FaceAnimal animal = static_cast<FaceAnimal>(a);
        for (int b = 0; b<5; ++b) {
            FaceBackground background = static_cast<FaceBackground>(b);
            deck_.push_back(new Card(animal, background));
            //creer une nouvelle carte et tocker son pointeur dans le paquet
            //push_back vient de std::vector
        }
    }
    shuffle();
}
