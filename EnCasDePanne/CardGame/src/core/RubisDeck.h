//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef RUBISDECK_H
#define RUBISDECK_H

#include "DeckFactory.h"
#include "Rubis.h"

//paquet de rubis : 3*1, 2*2, 1*3, 1*4
class RubisDeck: public DeckFactory<Rubis>{
public:
    static RubisDeck& make_RubisDeck();//Singleton
    RubisDeck(const RubisDeck&) = delete;//on interdit le constructeur de copie
    RubisDeck& operator = (const RubisDeck& ) = delete;// on iterdit l'operateur d'affectation
private:
    //cree 7 rubis
    RubisDeck();
};


#endif //RUBISDECK_H
