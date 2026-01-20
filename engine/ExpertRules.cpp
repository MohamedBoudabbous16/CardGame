//
// Created by Mohamed Boudabbous on 2025-11-18.
//


#include "ExpertRules.h"

#include "Game.h"
#include "Player.h"
#include "Card.h"
#include "CardEffectContext.h"
#include "CardEffectFactory.h"
#include "Types.h"

//  Delegation à BasicRules

bool ExpertRules::isValid(const Game& game) const {
    return basicRules_.isValid(game);
}

bool ExpertRules::gameOver(const Game& game) const {
    return basicRules_.gameOver(game);
}

bool ExpertRules::roundOver(const Game& game) const {
    return basicRules_.roundOver(game);
}

const Player& ExpertRules::getNextPlayer(const Game& game) const {
    return basicRules_.getNextPlayer(game);
}

//  Application des effets de cartes
bool ExpertRules::isValidAndApplyEffect(const Game& game,
                                        CardEffectContext& ctx) const
{
    //  Verifier la regle de base (paire sur animal ou couleur)
    if (!basicRules_.isValid(game)) {
        return false;
    }
    //  Coup valide -> appliquer l'effet de la carte courante
    applyCardEffect(ctx);
    return true;
}
void ExpertRules::applyCardEffect(CardEffectContext& ctx) const {
    const Game& game = ctx.game();
    const Card* card = game.getCurrentCard();
    if (!card) {
        return; // aucune carte courante donc pas d'effect
    }

    //  recuperer l'animal de la carte
    FaceAnimal animal = static_cast<FaceAnimal>(*card);

    // demande de l'effet correspondant  la factory
    auto effect = CardEffectFactory::makeEffect(animal);
    if (!effect) {
        return;
    }
    // On applique l'effet dans le contexte
    effect->apply(ctx);
}

