// Created by Mohamed Boudabbous on 2025-11-25.
//

#ifndef CARDEFFECTFACTORY_H
#define CARDEFFECTFACTORY_H

#include <memory>
#include "Types.h"
#include "CardEffect.h"

/**
 * Fabrique d'effets de cartes en mode regles expert.
 *
 * Elle crée un objet CardEffect approprié à partir de l'animal
 * figurant sur la carte (Crab, Penguin, Octopus, Turtle, Walrus).
 */
class CardEffectFactory {
public:
    /**
     * Crée l'effet correspondant à l'animal de la carte.
     * Retourne:
     *   - un std::unique_ptr<CardEffect> si un effet est defini,
     *   - nullptr si aucun effet n'est associé.
     */
    static std::unique_ptr<CardEffect> makeEffect(FaceAnimal animal);
};

#endif // CARDEFFECTFACTORY_H
