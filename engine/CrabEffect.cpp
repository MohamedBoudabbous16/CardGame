//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "CrabEffect.h"

#include <iostream>

#include "CardEffectContext.h"

/**
* Effet du crabe :
* Le joueur doit rejouer immediatement.
*
* Cette methode ne modifie pas directement le deroulement du tour.
* Elle se contente de signaler l'effet via le contexte.
* La boucle de jeu (ConsoleApp) interprete ensuite ce signal
* et permet au joueur de rejouer (sans appeler advance()).
* La gestion complete de la reprise de tour est effectuee dans :
*  ConsoleApp (runExpertRulesDisplay) verifie le flag mustReplay()
* TurnManager gere ensuite quel joueur joue ou rejoue
* Rules controle la validite du second coup
  */

void CrabEffect::apply(CardEffectContext& ctx) {

    std::cout
        << "Effet du crabe : vous devrez rejouer immediatement. "
        << "Si la deuxieme carte ne fait pas de paire, vous serez elimine de la manche.\n";
    ctx.setMustReplay(true);
}
