//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "RoundManager.h"

#include "Game.h"
#include "RubisDeck.h"
#include "Player.h"
#include "Board.h"
#include "Types.h"
#include "Exceptions.h"

#include <array>

namespace {

    struct StartSlot {
        Letter row;
        Number col;
    };

    using StartConfig = std::array<StartSlot, 3>;

    // Index : static_cast<int>(Side)
    const std::array<StartConfig, 4> kStartConfigs = {{
        // Side::top  (0)
        StartConfig{{
            { Letter::A, Number::Two   },
            { Letter::A, Number::Three },
            { Letter::A, Number::Four  }
        }},
        // Side::bottom  (1)
        StartConfig{{
            { Letter::E, Number::Two   },
            { Letter::E, Number::Three },
            { Letter::E, Number::Four  }
        }},
        // Side::left  (2)
        StartConfig{{
            { Letter::B, Number::One },
            { Letter::C, Number::One },
            { Letter::D, Number::One }
        }},
        // Side::right  (3)
        StartConfig{{
            { Letter::B, Number::Five },
            { Letter::C, Number::Five },
            { Letter::D, Number::Five }
        }}
    }};
}

RoundManager::RoundManager(Game& game,
                           RubisDeck& rubisDeck)
    : game_(game),
      rubisDeck_(rubisDeck)
{
}

void RoundManager::revealInitialCardsForPlayers() {
    Board& board = game_.getBoard();
    for (auto& p : game_.getPlayers()) {
        Side side = p.getSide();
        auto idx = static_cast<std::size_t>(side);
        if (idx >= kStartConfigs.size()) {
            // ne devrait jamais arriver
            continue;
        }
        const StartConfig& cfg = kStartConfigs[idx];
        for (const auto& slot : cfg) {
            try {
                board.turnFaceUp(slot.row, slot.col);
            } catch (const OutOfRange&) {
                // Ne devrait pas arriver avec ces positions fixes
            }
        }
    }
}

void RoundManager::resetForNewRound() {
    game_.getBoard().allFacesDown();
    for (auto& p : game_.getPlayers()) {
        p.setActive(true);
        p.setDisplayMode(false);
    }
    // Reinitialiser l'historique des cartes dans Game :
    // etat avant appel : previousCard_ = P, currentCard_ = C
    game_.setCurrentCard(nullptr);
    // etat apres appel 1 : previousCard_ = C, currentCard_ = nullptr
    game_.setCurrentCard(nullptr);
    // etat apres appel 2 : previousCard_ = nullptr, currentCard_ = nullptr
}

Player* RoundManager::findRoundWinner() {
    Player* winner = nullptr;

    for (auto& p : game_.getPlayers()) {
        if (p.isActive()) {
            // si plus d'un joueur actif alors pas de gagnant
            // il faut exactement un joueur actif
            if (winner != nullptr) {
                return nullptr;
            }
            winner = &p;
        }
    }
    return winner;
}

void RoundManager::giveRubiesToWinner(Player* winner) {
    if (!winner) {
        return;
    }
    Rubis* rubis = rubisDeck_.getNext();
    if (rubis) {
        winner->addRubis(*rubis);
    }
}
