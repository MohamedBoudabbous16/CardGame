//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef PENGUINEFFECT_H
#define PENGUINEFFECT_H


#include "CardEffect.h"

/**
 * Effet du pingouin :
 * - Le joueur peut renverser une carte visible (autre que celle
 *   qu’il vient de retourner), si possible.
 * Implementation actuelle :
 *  si au moins 2 cartes sont face visible, on choisit la première carte visible differente de la position courante
 *  et on la retourne face cachée.
 */
class PenguinEffect : public CardEffect {
public:
    void apply(CardEffectContext& ctx) override;
};

#endif // PENGUINEFFECT_H

