//
// Created by Mohamed Boudabbous on 2025-11-18.
//


#ifndef CRABEFFECT_H
#define CRABEFFECT_H

#include "CardEffect.h"

/**
 * Effet du crabe :
 * - Le joueur doit rejouer immediatement.
 * - Si la 2e carte ne fait pas de paire, il est elimine.
 *
 * La logique complete "rejouer / élimination" sera gérée
 * dans les règles expertes / la boucle de jeu.
 * Ici, on ne fait pour l’instant qu’un effet "marqueur".
 */
class CrabEffect : public CardEffect {
public:
    void apply(CardEffectContext& ctx) override;
};

#endif // CRABEFFECT_H
