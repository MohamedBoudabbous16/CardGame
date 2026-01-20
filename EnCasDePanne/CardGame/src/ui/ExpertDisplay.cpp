// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "ExpertDisplay.h"
#include "Game.h"
#include "Board.h"
#include "Card.h"
#include "Types.h"
#include "Exceptions.h"

#include <vector>
#include <string>
#include <ostream>
struct VisibleCard {
    const Card* card;
    int rowIndex;
    int colIndex;
};

ExpertDisplay::ExpertDisplay(std::ostream& os)
    : out_(os)
{
}

void ExpertDisplay::print(const Game& game) const {
    const Board& board = game.getBoard();
    std::vector<VisibleCard> visible;
    // On parcourt tout le plateau 5x5
    for (int r = 0; r < 5; ++r) {
        Letter row = static_cast<Letter>(r);// A..E
        for (int c = 0; c < 5; ++c) {
            Number col = static_cast<Number>(c + 1);// One..Five
            try {
                if (board.isFaceUp(row, col)) {
                    const Card* card = board.getCard(row, col);
                    if (card) {
                        visible.push_back(VisibleCard{card, r, c});
                    }
                }
            } catch (const OutOfRange&) {
                // Ne devrait pas arriver avec ces indices fixes, on ignore.
            }
        }
    }
    if (visible.empty()) {
        out_ << "(aucune carte visible)\n";
        return;
    }
    // toutes les cartes ont le meme nombre de lignes (3)
    int cardRows = visible.front().card->getNRows();
    // Icci on affiche les cartes visibles en 3x3 cote à cote
    for (int rowInCard = 0; rowInCard < cardRows; ++rowInCard) {
        for (std::size_t i = 0; i < visible.size(); ++i) {
            const Card* card = visible[i].card;
            std::string line = (*card)(rowInCard);
            //out_ << line;
            // if (i + 1 < visible.size()) {
            //     out_ << ' ';
            // }
            //correction pour un bug dans affichage expert
            out_ << line << ' ';
        }
        out_ << '\n';
    }
    // Ligne des positions (ex: A1 D1 B4 D3)
    for (std::size_t i = 0; i < visible.size(); ++i) {
        char rowChar = static_cast<char>('A' + visible[i].rowIndex);   // 0->A
        char colChar = static_cast<char>('1' + visible[i].colIndex);   // 0->1
        //out_ << rowChar << colChar;
        // if (i + 1 < visible.size()) {
        //     out_ << ' ';
        // }
        //correction pour un bug dans affichage expert
        out_ << ' ' << rowChar << colChar;
        if (i + 1 < visible.size()) {
            out_ << ' ';
        }
    }       //<< ''
    out_ << '\n';
}
