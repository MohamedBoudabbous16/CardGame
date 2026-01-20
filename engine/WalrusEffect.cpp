// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "WalrusEffect.h"
#include "CardEffectContext.h"

#include "Board.h"
#include "Position.h"
#include "Types.h"
#include "Exceptions.h"
#include "Card.h"
#include <iostream>

void WalrusEffect::apply(CardEffectContext& ctx) {
    Board& board = ctx.board();
    // On cherche une case avec une carte face cachee pour l'interdire.
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            Letter row = static_cast<Letter>(r);
            Number col = static_cast<Number>(c + 1);
            try {
                Card* card = board.getCard(row, col);
                if (!card) {
                    // Case vide  on l'ignore en consequence.
                    continue;
                }
                //  interdire que des cartes face cachee.
                if (board.isFaceUp(row, col)) {
                    continue;
                }
                Position forbidden(row, col);
                ctx.forbidPosition(forbidden);
                char rowChar = static_cast<char>('A' + r);
                char colChar = static_cast<char>('1' + c);
                std::cout
                    << "Effet du morse : la position "
                    << rowChar << colChar
                    << " est desormais interdite pour le prochain joueur.\n";
                return; // une seule position interdite suffit
            } catch (const OutOfRange&) {

            }
        }
    }

    // Si aucune case cachee trouvee alors aucun effet.
}
