//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef TURTLEEFFECT_H
#define TURTLEEFFECT_H

#include "CardEffect.h"

/**
 * Effet de la tortue :
 * - Le prochain joueur saute son tour.
 *
 * Implémentation : on utilise TurnManager::markSkipNext().
 * cet effet n est pas applique directement icci
 * implemente par turnMnager adavance
 */
class TurtleEffect : public CardEffect {
public:
    void apply(CardEffectContext& ctx) override;
};

#endif // TURTLEEFFECT_H
