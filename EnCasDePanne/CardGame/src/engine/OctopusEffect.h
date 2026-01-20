//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef OCTOPUSEFFECT_H
#define OCTOPUSEFFECT_H


#include "CardEffect.h"

/**
 * Effet de la pieuvre :
 * - La carte est echangée de position avec une carte adjacente
 *   (haut, bas, gauche, droite).
 * - La carte adjacente peut etre cachee ou visible et demeure inchangee
 *   (on n’altère pas l’état faceUp/faceDown, seulement la carte associée).
 */
class OctopusEffect : public CardEffect {
public:
    void apply(CardEffectContext& ctx) override;
};

#endif // OCTOPUSEFFECT_H

