//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "TurtleEffect.h"

#include <iostream>

#include "CardEffectContext.h"
#include "TurnManager.h"

void TurtleEffect::apply(CardEffectContext& ctx) {
    // On indique au TurnManager que le prochain joueur sera saute.
    std::cout
       << "Effet de la tortue : le prochain joueur sautera son tour "
       << "et, ce meme joueur, ne pourra pas perdre sur ce coup.\n";
    ctx.turnManager().markSkipNext();
}
