//
// Created by Mohamed Boudabbous on 2025-11-18.
//


#ifndef WALRUSEFFECT_H
#define WALRUSEFFECT_H

#include "CardEffect.h"

/**
 * Effet du morse :
 * - Permet d’interdire au prochain joueur de choisir une certaine carte.
 *
 * l'effect chosis une carte cache rt enregistre cette position dans le CardEffectContext via forbidPosition().
 * La ConsoleApp verifie ensuite cette position a chaque saisie.
 */
class WalrusEffect : public CardEffect {
public:
    void apply(CardEffectContext& ctx) override;
};

#endif // WALRUSEFFECT_H


