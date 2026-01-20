#include "PenguinEffect.h"
#include "CardEffectContext.h"

#include "Board.h"
#include "Position.h"
#include "Types.h"
#include "Exceptions.h"

#include <vector>
#include <iostream>

void PenguinEffect::apply(CardEffectContext& ctx) {
    Board& board = ctx.board();

    //  si la position courante n’a pas ete fixee,
    // on n’applique pas l’effet
    if (!ctx.hasCurrentPosition()) {
        return;
    }
    const Position& currentPos = ctx.currentPosition();
    // On cherche toutes les cartes visibles
    struct VisiblePos {
        Letter row;
        Number col;
    };
    std::vector<VisiblePos> visibles;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            Letter row = static_cast<Letter>(r);
            Number col = static_cast<Number>(c + 1); // One..Five

            try {
                if (board.isFaceUp(row, col)) {
                    visibles.push_back({row, col});
                }
            } catch (const OutOfRange&) {
                // Ne devrait pas arriver pour r,c dans [0,4], on ignore au cas où.
            }
        }
    }

    // une seule carte visible (celle qu’on vient de retourner), ou aucune alors aucun effet.
    if (visibles.size() <= 1) {
        return;
    }

    // On cherche une carte visible differente de la position courante.
    for (const auto& v : visibles) {
        Position posV(v.row, v.col);
        if (posV == currentPos) {
            continue;
        }

        // On l'a trouvé donc  on la remet face cachée.
        try {
            board.turnFaceDown(v.row, v.col);

            char rowChar = static_cast<char>('A' + letterToIndex(v.row));
            char colChar = static_cast<char>('1' + numberToIndex(v.col));

            std::cout
                << "Effet du pingouin : la carte " << rowChar << colChar
                << " est retournee face cachee.\n";

        } catch (const OutOfRange&) {
            // Ne devrait pas arriver, mais on ignore en cas d’erreur.
        }
        break; // un seul renversement
    }
}
