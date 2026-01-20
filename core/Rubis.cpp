//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "Rubis.h"
#include <ostream>

/**
 * Constructeur prive appele uniquement par RubisDeck.
 *
 * @param value valeur entiere du rubis (garantie dans [1,4])
 */
Rubis::Rubis(int value) :value_(value)
{
    //RubisDeck garantit value dans [1, 4]
}

/**
 * surcharge d'operateur:
 * Affiche la valeur du rubis sur le flux donne.
 *
 * @param os flux de sortie
 * @param r rubis a afficher
 * @return flux de sortie
 */
std::ostream& operator << (std::ostream& os, const Rubis& r){
    os <<static_cast<int>(r);// on converit r en int on affecte la conversion à os
    return os;
}