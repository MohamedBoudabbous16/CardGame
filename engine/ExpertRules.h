//
// Created by Mohamed Boudabbous on 2025-11-18.
//


#ifndef EXPERTRULES_H
#define EXPERTRULES_H

#include "Rules.h"
#include "BasicRules.h"
#include "Types.h"

class CardEffectContext;
//implemente la classe abstraite Rules
/**
 * Regles "expertes" :
 *  - reutilise BasicRules pour la validation de base
 *  - ajoute l'application des effets de cartes (crabe, tortue,
 *    pingouin, morse, pieuvre) via CardEffectFactory.
 *
 * L’interface Rules reste la même, on ajoute simplement une méthode
 * publique spécifique aux règles expertes : applyCardEffect(...)
 * qui sera appelee depuis la boucle de jeu expert.
 */
class ExpertRules : public Rules {
public:
    ExpertRules() = default;

    //  Implémentation de Rules en deleguant à BasicRules

    bool isValid(const Game& game) const override;
    bool gameOver(const Game& game) const override;
    bool roundOver(const Game& game) const override;
    const Player& getNextPlayer(const Game& game) const override;

    //Specifique aux regles expertes

    /**
     * Vérifie la validité de base (comme BasicRules::isValid)
     * ET applique ensuite l'effet de la carte via la CardEffectFactory
     * en utilisant le contexte passé.
     *
     * Retourne false si le coup est invalide, true sinon.
     */
    bool isValidAndApplyEffect(const Game& game, CardEffectContext& ctx) const;

    /**
     * Applique l'effet associé à la carte courante dans le contexte.
     * (si aucune carte courante ou animal inconnu → ne fait rien)
     */
    void applyCardEffect(CardEffectContext& ctx) const;

private:
    // On garde une instance interne de BasicRules pour la logique de base.
    mutable BasicRules basicRules_;
};




#endif //EXPERTRULES_H
