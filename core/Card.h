//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef CARD_H
#define CARD_H

#include <string>
#include "Types.h"

class CardDeck;
class Card {
public:

    int getNRows() const {
        return 3;
    }
    //acces a la rangee
    std::string operator()(int row)const;
    //opérateurs de conversion de type FaceAnimal et
    //FaceBackground
    operator FaceAnimal() const {
        return animal_;
    }
    operator FaceBackground() const {
        return background_;
    }

private:
    FaceAnimal animal_;
    FaceBackground background_;

    Card (FaceAnimal animal_,FaceBackground background_ );
    friend class CardDeck;
    // Un objet de type Card doit avoir un constructeur privé. Ce n’est que l’objet CardDeck, qui y
    // aura accès grâce à une déclaration friend, qui pourra créer des cartes.
};



#endif //CARD_H
