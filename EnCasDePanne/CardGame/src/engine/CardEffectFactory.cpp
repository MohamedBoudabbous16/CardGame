// Created by Mohamed Boudabbous on 2025-11-25.
//

#include "CardEffectFactory.h"

#include <array>
#include <functional>

#include "CrabEffect.h"
#include "PenguinEffect.h"
#include "OctopusEffect.h"
#include "TurtleEffect.h"
#include "WalrusEffect.h"




#include <utility>


namespace {
    /**
     * creation d'instances des effects
     */
    using Creator = std::unique_ptr<CardEffect>(*)();

    std::unique_ptr<CardEffect> createCrab() {
        return std::make_unique<CrabEffect>();
    }

    std::unique_ptr<CardEffect> createPenguin() {
        return std::make_unique<PenguinEffect>();
    }

    std::unique_ptr<CardEffect> createOctopus() {
        return std::make_unique<OctopusEffect>();
    }

    std::unique_ptr<CardEffect> createTurtle() {
        return std::make_unique<TurtleEffect>();
    }

    std::unique_ptr<CardEffect> createWalrus() {
        return std::make_unique<WalrusEffect>();
    }

    /**
    * Tableau de pointeurs sur fonctions creant les effets
     * selon la valeur de l enum FaceAnimal.
     */
    constexpr std::array<Creator, 5> EFFECT_CREATORS = {
        &createCrab,     // FaceAnimal::Crab    -> index 0
        &createPenguin,  // FaceAnimal::Penguin -> index 1
        &createOctopus,  // FaceAnimal::Octopus -> index 2
        &createTurtle,   // FaceAnimal::Turtle  -> index 3
        &createWalrus    // FaceAnimal::Walrus  -> index 4
    };

    /**
     *
     * @param animal
     * @return indice dans EFFECT_CREATORS
     */
    std::size_t toIndex(FaceAnimal animal) {
        return static_cast<std::size_t>(animal);
    }

}

/**
 * cree une instance d'effet selon l'animal indique
 * si indice invalide ou aucun createur n'existe:
 * revoie nullptr
 * @param animal
 * @return unique_ptr vers l'objet CardEffect qui correspond
 */
std::unique_ptr<CardEffect> CardEffectFactory::makeEffect(FaceAnimal animal) {
    const std::size_t idx = toIndex(animal);
    if (idx >= EFFECT_CREATORS.size()) {
        // Securite si enum serait modifiee
        return nullptr;
    }

    Creator creator = EFFECT_CREATORS[idx];
    if (!creator) {
        return nullptr;
    }
    return creator();
}