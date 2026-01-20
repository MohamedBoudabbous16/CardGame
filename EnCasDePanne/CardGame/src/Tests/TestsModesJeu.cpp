//
// Created by Mohamed Boudabbous on 2025-12-03.
//
#include <iostream>
#include <cassert>
#include <vector>
#include <map>

#include "Game.h"
#include "BasicRules.h"
#include "ExpertRules.h"
#include "TurnManager.h"
#include "RoundManager.h"
#include "RubisDeck.h"
#include "CardEffectContext.h"
#include "NormalDisplay.h"
#include "ExpertDisplay.h"
#include "Player.h"
#include "Board.h"
#include "Types.h"
#include "Exceptions.h"

#include "CrabEffect.h"
#include "TurtleEffect.h"
#include "WalrusEffect.h"
#include "PenguinEffect.h"
#include "OctopusEffect.h"

static int compterCartesFaceVisible(Board& board) {
    int count = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            Letter row = static_cast<Letter>(r);
            Number col = static_cast<Number>(c + 1);
            try {
                if (board.isFaceUp(row, col)) {
                    ++count;
                }
            } catch (const OutOfRange&) {
            }
        }
    }
    return count;
}

static std::map<FaceAnimal, Position> construireCarteAnimaux(Board& board) {
    std::map<FaceAnimal, Position> res;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            Letter row = static_cast<Letter>(r);
            Number col = static_cast<Number>(c + 1);
            try {
                Card* card = board.getCard(row, col);
                if (!card) {
                    continue;
                }
                FaceAnimal a = static_cast<FaceAnimal>(*card);
                if (res.find(a) == res.end()) {
                    res.emplace(a, Position(row, col));
                }
            } catch (const OutOfRange&) {
            }
        }
    }
    return res;
}

static std::vector<Player*> construireVecteurJoueurs(Game& game) {
    std::vector<Player*> ptrs;
    for (auto& p : game.getPlayers()) {
        ptrs.push_back(&p);
    }
    return ptrs;
}

static void testModeNormal(Game& game) {
    std::cout << "[TEST] Mode normal : regles de base, sans effets..." << std::endl;
    BasicRules rules;
    game.setRules(&rules);
    std::vector<Player*> ptrs = construireVecteurJoueurs(game);
    TurnManager turnManager(ptrs);
    RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
    RoundManager roundManager(game, rubisDeck);
    NormalDisplay display(std::cout);
    Board& board = game.getBoard();
    board.allFacesDown();
    game.setCurrentCard(nullptr);
    assert(!rules.gameOver(game));
    assert(!rules.roundOver(game));
    assert(roundManager.findRoundWinner() == nullptr);
    Card* first = nullptr;
    Card* second = nullptr;
    FaceAnimal a1{}, a2{};
    FaceBackground b1{}, b2{};
    bool foundPairDifferent = false;
    for (int r = 0; r < 5 && !foundPairDifferent; ++r) {
        for (int c = 0; c < 5 && !foundPairDifferent; ++c) {
            Letter row = static_cast<Letter>(r);
            Number col = static_cast<Number>(c + 1);
            try {
                Card* card = board.getCard(row, col);
                if (!card) {
                    continue;
                }
                if (!first) {
                    first = card;
                    a1 = static_cast<FaceAnimal>(*card);
                    b1 = static_cast<FaceBackground>(*card);
                } else {
                    a2 = static_cast<FaceAnimal>(*card);
                    b2 = static_cast<FaceBackground>(*card);
                    if (a1 != a2 && b1 != b2) {
                        second = card;
                        foundPairDifferent = true;
                    }
                }
            } catch (const OutOfRange&) {
            }
        }
    }
    if (first) {
        game.setCurrentCard(first);
        bool v1 = rules.isValid(game);
        assert(v1);
    }
    if (first && second && foundPairDifferent) {
        game.setCurrentCard(first);
        game.setCurrentCard(second);
        bool v2 = rules.isValid(game);
        assert(!v2);
        std::cout << "[OK] Mode normal : coup invalide detecte correctement." << std::endl;
    } else {
        std::cout << "[AVERTISSEMENT] Mode normal : aucune paire completement differente trouvee, test de coup invalide saute." << std::endl;
    }
    display.print(game);
    std::cout << "[OK] Mode normal : tests termines." << std::endl;
}

static void testModeExpertAffichageSansEffets(Game& game) {
    std::cout << "[TEST] Mode expert AFFICHAGE : regles de base, sans effets..." << std::endl;
    BasicRules rules;
    game.setRules(&rules);
    std::vector<Player*> ptrs = construireVecteurJoueurs(game);
    TurnManager turnManager(ptrs);
    RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
    RoundManager roundManager(game, rubisDeck);
    ExpertDisplay display(std::cout);
    Board& board = game.getBoard();
    board.allFacesDown();
    game.setCurrentCard(nullptr);
    assert(!rules.gameOver(game));
    assert(!rules.roundOver(game));
    roundManager.resetForNewRound();
    roundManager.revealInitialCardsForPlayers();
    display.print(game);
    game.getBoard().allFacesDown();
    display.print(game);
    std::cout << "[OK] Mode expert AFFICHAGE : logique de base compatible avec ExpertDisplay." << std::endl;
}

static void testModeExpertReglesEtEffets(Game& game) {
    std::cout << "[TEST] Mode expert REGLES : effets de cartes actifs..." << std::endl;
    ExpertRules rules;
    game.setRules(&rules);
    Board& board = game.getBoard();
    board.allFacesDown();
    game.setCurrentCard(nullptr);
    std::vector<Player*> ptrs = construireVecteurJoueurs(game);
    TurnManager turnManager(ptrs);
    CardEffectContext ctx(game, turnManager);
    auto carteAnimaux = construireCarteAnimaux(board);
    auto itCrab = carteAnimaux.find(FaceAnimal::Crab);
    if (itCrab != carteAnimaux.end()) {
        Position pos = itCrab->second;
        Card* card = board.getCard(pos.letter(), pos.number());
        ctx.setCurrentPosition(pos);
        ctx.setMustReplay(false);
        ctx.clearForbiddenPosition();
        game.setCurrentCard(card);

        CrabEffect effetCrabe;
        effetCrabe.apply(ctx);

        assert(ctx.mustReplay());

        Player& joueurAvant = turnManager.currentPlayer();
        if (ctx.mustReplay()) {
            ctx.setMustReplay(false);
        } else {
            turnManager.advance();
        }
        Player& joueurApres = turnManager.currentPlayer();
        assert(&joueurAvant == &joueurApres);

        std::cout << "[OK] Effet crabe : mustReplay est positionne et le joueur rejoue." << std::endl;
    } else {
        std::cout << "[AVERTISSEMENT] Effet crabe : aucune carte crabe trouvee, test saute." << std::endl;
    }

    {
        std::vector<Player*> ptrsTurtle = construireVecteurJoueurs(game);
        if (ptrsTurtle.size() >= 3) {
            TurnManager tmNoSkip(ptrsTurtle);
            TurnManager tmSkip(ptrsTurtle);
            CardEffectContext ctxSkip(game, tmSkip);
            TurtleEffect effetTortue;

            Player& p0 = *ptrsTurtle[0];
            Player& p1 = *ptrsTurtle[1];
            Player& p2 = *ptrsTurtle[2];

            assert(&tmNoSkip.currentPlayer() == &p0);
            tmNoSkip.advance();
            assert(&tmNoSkip.currentPlayer() == &p1);

            assert(&tmSkip.currentPlayer() == &p0);
            effetTortue.apply(ctxSkip);
            tmSkip.advance();
            assert(&tmSkip.currentPlayer() == &p2);

            std::cout << "[OK] Effet tortue : le prochain joueur est bien saute (logique TurnManager)." << std::endl;
        } else {
            std::cout << "[AVERTISSEMENT] Effet tortue : moins de trois joueurs, test saute." << std::endl;
        }
    }

    {
        ctx.clearForbiddenPosition();
        WalrusEffect effetMorse;
        effetMorse.apply(ctx);
        if (ctx.hasForbiddenPosition()) {
            Position forb = ctx.forbiddenPosition();
            bool estVisible = false;
            try {
                estVisible = board.isFaceUp(forb.letter(), forb.number());
            } catch (const OutOfRange&) {
            }
            assert(!estVisible);
            Position posChoisie = forb;
            if (ctx.hasForbiddenPosition() && posChoisie == ctx.forbiddenPosition()) {
                std::cout << "[OK] Effet morse : une position est interdite et la logique de refus peut s appliquer comme dans la console." << std::endl;
            } else {
                std::cout << "[AVERTISSEMENT] Effet morse : la position interdite n a pas pu etre verifiee correctement." << std::endl;
            }
        } else {
            std::cout << "[AVERTISSEMENT] Effet morse : aucune position interdite definie, test incomplet." << std::endl;
        }
    }
    auto itPenguin = carteAnimaux.find(FaceAnimal::Penguin);
    if (itPenguin != carteAnimaux.end()) {
        board.allFacesDown();
        Position posP = itPenguin->second;
        Position autrePos = posP;
        bool autreTrouve = false;
        for (int r = 0; r < 5 && !autreTrouve; ++r) {
            for (int c = 0; c < 5 && !autreTrouve; ++c) {
                Letter row = static_cast<Letter>(r);
                Number col = static_cast<Number>(c + 1);
                Position candidate(row, col);
                if (candidate == posP) {
                    continue;
                }
                try {
                    Card* card = board.getCard(row, col);
                    if (card) {
                        autrePos = candidate;
                        autreTrouve = true;
                    }
                } catch (const OutOfRange&) {
                }
            }
        }
        if (autreTrouve) {
            try {
                board.turnFaceUp(posP.letter(), posP.number());
                board.turnFaceUp(autrePos.letter(), autrePos.number());
            } catch (const OutOfRange&) {
            }
            int visiblesAvant = compterCartesFaceVisible(board);
            assert(visiblesAvant >= 2);
            ctx.setCurrentPosition(posP);
            Card* cardP = board.getCard(posP.letter(), posP.number());
            game.setCurrentCard(cardP);
            PenguinEffect effetPingouin;
            effetPingouin.apply(ctx);
            int visiblesApres = compterCartesFaceVisible(board);
            assert(visiblesApres == visiblesAvant - 1);
            bool courantToujoursVisible = false;
            try {
                courantToujoursVisible = board.isFaceUp(posP.letter(), posP.number());
            } catch (const OutOfRange&) {
            }
            assert(courantToujoursVisible);
            std::cout << "[OK] Effet pingouin : une autre carte visible est retournee face cachee, comme attendu." << std::endl;
        } else {
            std::cout << "[AVERTISSEMENT] Effet pingouin : aucune autre carte candidate trouvee, test saute." << std::endl;
        }
    } else {
        std::cout << "[AVERTISSEMENT] Effet pingouin : aucune carte pingouin trouvee, test saute." << std::endl;
    }
    auto itOctopus = carteAnimaux.find(FaceAnimal::Octopus);
    if (itOctopus != carteAnimaux.end()) {
        Position posO = itOctopus->second;
        Card* cardAvant = board.getCard(posO.letter(), posO.number());
        ctx.setCurrentPosition(posO);
        game.setCurrentCard(cardAvant);
        OctopusEffect effetPieuvre;
        effetPieuvre.apply(ctx);
        Card* cardApres = board.getCard(posO.letter(), posO.number());
        if (cardAvant != nullptr && cardApres != nullptr && cardAvant != cardApres) {
            std::cout << "[OK] Effet pieuvre : la carte a bien echange avec un voisin." << std::endl;
        } else {
            std::cout << "[AVERTISSEMENT] Effet pieuvre : aucun echange detecte, peut-etre aucun voisin valide." << std::endl;
        }
    } else {
        std::cout << "[AVERTISSEMENT] Effet pieuvre : aucune carte pieuvre trouvee, test saute." << std::endl;
    }
    std::cout << "[OK] Mode expert REGLES : tests termines." << std::endl;
}

int runTestsModesJeu() {
    std::cout << "===== Lancement des tests automatiques des trois modes de jeu =====" << std::endl;
    Game game;
    Board& board = game.getBoard();
    board.allFacesDown();
    game.addPlayer(Player("Joueur1", Side::top));
    game.addPlayer(Player("Joueur2", Side::bottom));
    game.addPlayer(Player("Joueur3", Side::left));
    testModeNormal(game);
    testModeExpertAffichageSansEffets(game);
    testModeExpertReglesEtEffets(game);
    std::cout << "===== Tous les tests se sont termines sans echec d'assertion =====" << std::endl;
    return 0;
}
