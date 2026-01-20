// Created by Mohamed Boudabbous on 2025-11-25.
//

#include "OctopusEffect.h"
#include "CardEffectContext.h"

#include "Board.h"
#include "Position.h"
#include "Types.h"
#include "Exceptions.h"
#include "Card.h"
#include <iostream>

void OctopusEffect::apply(CardEffectContext& ctx) {
    //si position pas fixe on n'applique rien
    if (!ctx.hasCurrentPosition()) {
        return;
    }

    Board& board = ctx.board();
    const Position& pos = ctx.currentPosition();

    int r = letterToIndex(pos.letter());
    int c = numberToIndex(pos.number());

    Card* currentCard = nullptr;
    try {
        currentCard = board.getCard(pos.letter(), pos.number());
    } catch (const OutOfRange&) {
        // Position invalide donc aucun effet.
        return;
    }
    if (!currentCard) {
        // pas de carte aucun effet.
        return;
    }
    // Offsets pour les 4 voisins possibles : haut, bas, gauche, droite.
    static const int dRow[4] = {-1, 1, 0, 0};
    static const int dCol[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i) {
        int nr = r + dRow[i];
        int nc = c + dCol[i];

        // on ne depasse pas les bornes du plateau 5×5.
        if (nr < 0 || nr >= 5 || nc < 0 || nc >= 5) {
            continue;
        }
        Letter nRow = static_cast<Letter>(nr);
        Number nCol = static_cast<Number>(nc + 1);
        try {
            Card* neighbor = board.getCard(nRow, nCol);
            if (!neighbor) {
                // Cellule vide: on ignore .
                continue;
            }
            // On échange  les pointeurs vers les cartes.
            // Les etats faceUp/faceDown restent attaches aux cases.
            board.setCard(pos.letter(), pos.number(), neighbor);
            board.setCard(nRow, nCol, currentCard);

            // Message pour le joueur
            char fromRow = static_cast<char>('A' + r);
            char fromCol = static_cast<char>('1' + c);
            char toRow   = static_cast<char>('A' + nr);
            char toCol   = static_cast<char>('1' + nc);

            std::cout
                << "Effet de la pieuvre : la carte " << fromRow << fromCol
                << " a echange sa position avec " << toRow << toCol << ".\n";
            return;
        } catch (const OutOfRange&) {
            // Peut arriver pour une case interdite ,
            // on ignore et on essaie le voisin suivant.
            continue;
        }
    }

    // Si aucun voisin valide trouve, aucun effet.
}
