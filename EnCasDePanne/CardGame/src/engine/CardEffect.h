//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef CARDEFFECT_H
#define CARDEFFECT_H

class CardEffectContext;


/**
 * Interface de base pour tous les effets de cartes
 * (pieuvre, pingouin, morse, crabe, tortue, etc.).
 *
 * Chaque effet modifie l'état du jeu via un CardEffectContext.
 */
class CardEffect {
public:
    virtual ~CardEffect() = default;

    /**
     * Applique l'effet de la carte dans le contexte donne.
     */
    virtual void apply(CardEffectContext& context) = 0;
};
// son cpp est vide


#endif //CARDEFFECT_H
