// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "ConsoleApp.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include <array>
#include "ExpertRules.h"
#include "CardEffectContext.h"
#include "Game.h"
#include "BasicRules.h"
#include "RubisDeck.h"
#include "TurnManager.h"
#include "RoundManager.h"
#include "ConsoleInputReader.h"
#include "NormalDisplay.h"
#include "Player.h"
#include "Exceptions.h"
#include "Position.h"
#include "Board.h"
#include "ExpertDisplay.h"

/**
 * affichage normal et display normal
 */
void ConsoleApp::runNormalDisplay() {
    std::cout << "=== Memoarr! (version console - mode normal) ===\n\n";

    ConsoleInputReader input;
    NormalDisplay display(std::cout);

    std::cout << "Regles de base selectionnees (mode normal: regles normales et affichage normale).\n\n";
    // Nombre de joueurs
    int nPlayers = input.askNumberOfPlayers();
    // Création du jeu et des regles
    Game game;
    BasicRules rules;
    game.setRules(&rules);
    // Ajout des joueurs (avec cotes distincts)
    std::array<bool, 4> usedSides{};  // index = static_cast<std::size_t>(Side)
    for (int i = 1; i <= nPlayers; ++i) {
        std::string name = input.askPlayerName(i);

        Side side;
        while (true) {
            side = input.askPlayerSide(i);
            std::size_t idx = static_cast<std::size_t>(side);
            if (idx >= usedSides.size()) {
                std::cout << "Cote invalide. Reessayez.\n";
                continue;
            }
            if (usedSides[idx]) {
                std::cout << "Ce cote est deja pris par un autre joueur. "
                             "Choisissez-en un autre.\n";
                continue;
            }
            usedSides[idx] = true;
            break;
        }

        game.addPlayer(Player(name, side));
    }
    // TurnManager
    std::vector<Player*> playerPtrs;
    for (auto& p : game.getPlayers()) {
        playerPtrs.push_back(&p);
    }
    TurnManager turnManager(playerPtrs);
    // Recuperation du paquet de rubis (singleton)
    RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
    RoundManager roundManager(game, rubisDeck);
    // Affichage initial
    std::cout << "=== Etat initial du jeu ===\n";
    display.print(game);
    std::cout << "\n";

   //boucle pricipale du jeu
    while (!rules.gameOver(game)) {
        std::cout << "\n=== Nouvelle manche : " << game.getRound() + 1 << " ===\n";
        // Préparation de la manche
        roundManager.resetForNewRound();
        // 3 cartes temporairement visibles devant chaque joueur
        roundManager.revealInitialCardsForPlayers();
        std::cout << "\nCartes initiales (memorisation) :\n";
        display.print(game);
        // On recache tout avant de commencer réellement la manche
        game.getBoard().allFacesDown();
        std::cout << "\nLe plateau est maintenant cache. La manche commence.\n";
        display.print(game);
        //  boucle de mache
        while (!rules.roundOver(game)) {
            Player& current = turnManager.currentPlayer();
            std::cout << "\nAu tour de " << current.getName() << "...\n";
            display.print(game);
            // Demander une position au joueur
            Position pos = input.askPosition();
            Letter row = pos.letter();
            Number col = pos.number();
            Board& board = game.getBoard();
            try {
                // On tente de retourner la carte
                if (!board.turnFaceUp(row, col)) {
                    std::cout << "Cette carte est deja visible. Choisissez une autre position.\n";
                    continue;
                }
                // Mettre a jour la carte courante dans le Game
                Card* card = board.getCard(row, col);
                game.setCurrentCard(card);
                // Afficher apres le coup
                display.print(game);
                // Verifier la validite de ce meme coup
                if (!rules.isValid(game)) {
                    std::cout << "Mauvaise carte ! "
                              << current.getName()
                              << " est elimine pour cette manche.\n";
                    turnManager.eliminateCurrent();
                } else {
                    // le coup est valide donc on passe au prochain joueur
                    turnManager.advance();
                }
            } catch (const OutOfRange&) {
                std::cout << "Position invalide (hors plateau). Reessayez.\n";
            }
        }
        // la mache est fini
        Player* winner = roundManager.findRoundWinner();
        if (winner) {
            roundManager.giveRubiesToWinner(winner);
            std::cout << "\nManche terminee. Gagnant de la manche : "
                      << winner->getName() << "\n";
        } else {
            std::cout << "\nManche terminee sans gagnant unique.\n";
        }

        game.nextRound();
    }
 //La partie est finis
    for (auto& p : game.getPlayers()) {
        p.setDisplayMode(true);
    }
    std::vector<const Player*> ranking;
    for (const auto& p : game.getPlayers()) {
        ranking.push_back(&p);
    }
    std::sort(ranking.begin(), ranking.end(),
              [](const Player* a, const Player* b) {
                  return a->getNRubies() < b->getNRubies();
              });
    std::cout << "\n=== Classement final (du moins riche au plus riche) ===\n";
    for (const Player* p : ranking) {
        std::cout << *p << '\n';
    }
    if (!ranking.empty()) {
        const Player* winner = ranking.back();
        std::cout << "\nGagnant : " << winner->getName()
                  << " avec " << winner->getNRubies() << " rubis.\n";
    }
    std::cout << "\nMerci d'avoir joue !\n";
}

/**
 * affichage expert mais regle normales
 */
void ConsoleApp::runExpertDisplay() {
    std::cout << "=== Memoarr! (version console - mode expert AFFICHAGE) ===\n\n";
    ConsoleInputReader input;
    ExpertDisplay display(std::cout);
    std::cout << "Regles de base selectionnees (affichage expert, Sans effets de cartes).\n\n";
    int nPlayers = input.askNumberOfPlayers();
    Game game;
    BasicRules rules;
    game.setRules(&rules);
    std::array<bool, 4> usedSides{};
    for (int i = 1; i <= nPlayers; ++i) {
        std::string name = input.askPlayerName(i);
        Side side;
        while (true) {
            side = input.askPlayerSide(i);
            std::size_t idx = static_cast<std::size_t>(side);

            if (idx >= usedSides.size()) {
                std::cout << "Cote invalide. Reessayez.\n";
                continue;
            }
            if (usedSides[idx]) {
                std::cout << "Ce cote est deja pris par un autre joueur. "
                             "Choisissez-en un autre.\n";
                continue;
            }
            usedSides[idx] = true;
            break;
        }
        game.addPlayer(Player(name, side));
    }
    // TurnManager
    std::vector<Player*> playerPtrs;
    for (auto& p : game.getPlayers()) {
        playerPtrs.push_back(&p);
    }
    TurnManager turnManager(playerPtrs);
    // Rubis et RoundManager
    RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
    RoundManager roundManager(game, rubisDeck);
    // Affichage initial
    std::cout << "=== Etat initial du jeu ===\n";
    display.print(game);
    std::cout << "\n";
    // Boucle principale
    while (!rules.gameOver(game)) {
        std::cout << "\n=== Nouvelle manche : " << game.getRound() + 1 << " ===\n";
        roundManager.resetForNewRound();
        roundManager.revealInitialCardsForPlayers();
        std::cout << "\nCartes initiales (memorisation) :\n";
        display.print(game);
        // On recache tout:
        game.getBoard().allFacesDown();
        std::cout << "\nLe plateau est maintenant cache. La manche commence.\n";
        display.print(game);
        // Boucle de manche
        while (!rules.roundOver(game)) {
            Player& current = turnManager.currentPlayer();
            std::cout << "\nAu tour de " << current.getName() << "...\n";
            display.print(game);
            Position pos = input.askPosition();
            Letter row = pos.letter();
            Number col = pos.number();
            Board& board = game.getBoard();
            try {
                if (!board.turnFaceUp(row, col)) {
                    std::cout << "Cette carte est deja visible. Choisissez une autre position.\n";
                    continue;
                }
                Card* card = board.getCard(row, col);
                game.setCurrentCard(card);
                display.print(game);
                if (!rules.isValid(game)) {
                    std::cout << "Mauvaise carte ! "
                              << current.getName()
                              << " est elimine pour cette manche.\n";
                    turnManager.eliminateCurrent();
                } else {
                    turnManager.advance();
                }
            } catch (const OutOfRange&) {
                std::cout << "Position invalide (hors plateau). Reessayez.\n";
            }
        }
        Player* winner = roundManager.findRoundWinner();
        if (winner) {
            roundManager.giveRubiesToWinner(winner);
            std::cout << "\nManche terminee. Gagnant de la manche : "
                      << winner->getName() << "\n";
        } else {
            std::cout << "\nManche terminee sans gagnant unique.\n";
        }
        game.nextRound();
    }
    // la partie est fini
    for (auto& p : game.getPlayers()) {
        p.setDisplayMode(true);
    }
    std::vector<const Player*> ranking;
    for (const auto& p : game.getPlayers()) {
        ranking.push_back(&p);
    }
    std::sort(ranking.begin(), ranking.end(),
              [](const Player* a, const Player* b) {
                  return a->getNRubies() < b->getNRubies();
              });
    std::cout << "\n=== Classement final (du moins riche au plus riche) ===\n";
    for (const Player* p : ranking) {
        std::cout << *p << '\n';
    }
    if (!ranking.empty()) {
        const Player* winner = ranking.back();
        std::cout << "\nGagnant : " << winner->getName()
                  << " avec " << winner->getNRubies() << " rubis.\n";
    }
    std::cout << "\nMerci d'avoir joue !\n";
}
/**
 *icci : les effets (regles) et le dispalay expert
 **/
void ConsoleApp::runExpertRulesDisplay() {
    std::cout << "=== Memoarr! (version console - mode EXPERT REGLES) ===\n\n";
    ConsoleInputReader input;
    ExpertDisplay display(std::cout);
    std::cout << "Regles expertes selectionnees (effets de cartes actives, affichage expert).\n\n";
    int nPlayers = input.askNumberOfPlayers();
    Game game;
    ExpertRules rules;
    game.setRules(&rules);
    std::array<bool, 4> usedSides{};
    for (int i = 1; i <= nPlayers; ++i) {
        std::string name = input.askPlayerName(i);
        Side side;
        while (true) {
            side = input.askPlayerSide(i);
            std::size_t idx = static_cast<std::size_t>(side);
            if (idx >= usedSides.size()) {
                std::cout << "Cote invalide. Reessayez.\n";
                continue;
            }
            if (usedSides[idx]) {
                std::cout << "Ce cote est deja pris par un autre joueur. "
                             "Choisissez-en un autre.\n";
                continue;
            }
            usedSides[idx] = true;
            break;
        }

        game.addPlayer(Player(name, side));
    }
    std::vector<Player*> playerPtrs;
    for (auto& p : game.getPlayers()) {
        playerPtrs.push_back(&p);
    }
    TurnManager turnManager(playerPtrs);
    // Contexte pour les effets de cartes
    CardEffectContext effectCtx(game, turnManager);
    // Rubis et RoundManager
    RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
    RoundManager roundManager(game, rubisDeck);
    // Affichage initial
    std::cout << "=== Etat initial du jeu ===\n";
    display.print(game);
    std::cout << "\n";
    // Boucle principale du jeu
    while (!rules.gameOver(game)) {
        std::cout << "\n=== Nouvelle manche : " << game.getRound() + 1 << " ===\n";
        // on prepare la
        roundManager.resetForNewRound();
        effectCtx.clearForbiddenPosition();//renitialiser l'effet de morse
        // 3 cartes visibles temporairement
        roundManager.revealInitialCardsForPlayers();
        std::cout << "\nCartes initiales (memorisation) :\n";
        display.print(game);
        // On recache tout
        game.getBoard().allFacesDown();
        std::cout << "\nLe plateau est maintenant cache. La manche commence.\n";
        display.print(game);
        // Boucle de manche
        while (!rules.roundOver(game)) {
            Player& current = turnManager.currentPlayer();
            std::cout << "\nAu tour de " << current.getName() << "...\n";
            display.print(game);
            Board& board = game.getBoard();
            // Reset flags transitoires
            effectCtx.setMustReplay(false);
            Position pos(Letter::A, Number::One);
            while (true) {
                pos = input.askPosition();
                if (effectCtx.hasForbiddenPosition() &&
                    pos == effectCtx.forbiddenPosition()) {
                    std::cout << "Cette position a ete interdite par le morse. Choisissez une autre carte.\n";
                    continue;
                }
                Letter row = pos.letter();
                Number col = pos.number();
                try {
                    if (!board.turnFaceUp(row, col)) {
                        std::cout << "Cette carte est deja visible. Choisissez une autre position.\n";
                        continue;
                    }
                    const Card* card = board.getCard(row, col);
                    game.setCurrentCard(card);
                    effectCtx.setCurrentPosition(pos);
                    break;
                } catch (const OutOfRange&) {
                    std::cout << "Position invalide (hors plateau). Reessayez.\n";
                }
            }
            effectCtx.clearForbiddenPosition();//on consomme l'effet morse
            // Affichage apres le retournement des cartes
            display.print(game);
            // icci on verifie la validite et on applique l'effet
            if (!rules.isValidAndApplyEffect(game, effectCtx)) {
                std::cout << "Mauvaise carte ! "
                          << current.getName()
                          << " est elimine pour cette manche.\n";
                turnManager.eliminateCurrent();
            } else {
                if (effectCtx.mustReplay()) {
                    std::cout << current.getName()
                              << " rejoue immediatement (effet du crabe) !\n";
                    effectCtx.setMustReplay(false);
                    // pas de advance() icci vu le meme joueur rejoue
                } else {
                    // pas de crabe icci, leTurtle gere par TurnManager
                    turnManager.advance();
                }
            }
        }
        Player* winner = roundManager.findRoundWinner();
        if (winner) {
            roundManager.giveRubiesToWinner(winner);
            std::cout << "\nManche terminee. Gagnant de la manche : "
                      << winner->getName() << "\n";
        } else {
            std::cout << "\nManche terminee sans gagnant unique.\n";
        }
        game.nextRound();
    }
    // la fin de la partie
    for (auto& p : game.getPlayers()) {
        p.setDisplayMode(true);
    }
    std::vector<const Player*> ranking;
    for (const auto& p : game.getPlayers()) {
        ranking.push_back(&p);
    }
    std::sort(ranking.begin(), ranking.end(),
              [](const Player* a, const Player* b) {
                  return a->getNRubies() < b->getNRubies();
              });
    std::cout << "\n=== Classement final (du moins riche au plus riche) ===\n";
    for (const Player* p : ranking) {
        std::cout << *p << '\n';
    }
    if (!ranking.empty()) {
        const Player* winner = ranking.back();
        std::cout << "\nGagnant : " << winner->getName()
                  << " avec " << winner->getNRubies() << " rubis.\n";
    }
    std::cout << "\nMerci d'avoir joue !\n";
}

/**
 * effets experts mais affihage normal:
 */
void ConsoleApp::runExpertRulesNormalDisplay() {
    std::cout << "=== Memoarr! (version console - mode EXPERT REGLES AFFICHAGE NORMAL) ===\n\n";
    ConsoleInputReader input;
    NormalDisplay display(std::cout);
    std::cout << "Regles expertes selectionnees (effets de cartes actives, affichage normal).\n\n";
    int nPlayers = input.askNumberOfPlayers();
    Game game;
    ExpertRules rules;
    game.setRules(&rules);
    std::array<bool, 4> usedSides{};
    for (int i = 1; i <= nPlayers; ++i) {
        std::string name = input.askPlayerName(i);
        Side side;
        while (true) {
            side = input.askPlayerSide(i);
            std::size_t idx = static_cast<std::size_t>(side);
            if (idx >= usedSides.size()) {
                std::cout << "Cote invalide. Reessayez.\n";
                continue;
            }
            if (usedSides[idx]) {
                std::cout << "Ce cote est deja pris par un autre joueur. Choisissez-en un autre.\n";
                continue;
            }
            usedSides[idx] = true;
            break;
        }
        game.addPlayer(Player(name, side));
    }
    std::vector<Player*> playerPtrs;
    for (auto& p : game.getPlayers()) {
        playerPtrs.push_back(&p);
    }
    TurnManager turnManager(playerPtrs);
    CardEffectContext effectCtx(game, turnManager);
    RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
    RoundManager roundManager(game, rubisDeck);
    std::cout << "=== Etat initial du jeu ===\n";
    display.print(game);
    std::cout << "\n";
    while (!rules.gameOver(game)) {
        std::cout << "\n=== Nouvelle manche : " << game.getRound() + 1 << " ===\n";
        roundManager.resetForNewRound();
        effectCtx.clearForbiddenPosition();//renitialiser l'effet de morse
        roundManager.revealInitialCardsForPlayers();
        std::cout << "\nCartes initiales (memorisation) :\n";
        display.print(game);
        game.getBoard().allFacesDown();
        std::cout << "\nLe plateau est maintenant cache. La manche commence.\n";
        display.print(game);
        while (!rules.roundOver(game)) {
            Player& current = turnManager.currentPlayer();
            std::cout << "\nAu tour de " << current.getName() << "...\n";
            display.print(game);
            Board& board = game.getBoard();
            effectCtx.setMustReplay(false);
            Position pos(Letter::A, Number::One);
            while (true) {
                pos = input.askPosition();
                if (effectCtx.hasForbiddenPosition() && pos == effectCtx.forbiddenPosition()) {
                    std::cout << "Cette position a ete interdite par le morse. Choisissez une autre carte.\n";
                    continue;
                }
                Letter row = pos.letter();
                Number col = pos.number();
                try {
                    if (!board.turnFaceUp(row, col)) {
                        std::cout << "Cette carte est deja visible. Choisissez une autre position.\n";
                        continue;
                    }
                    const Card* card = board.getCard(row, col);
                    game.setCurrentCard(card);
                    effectCtx.setCurrentPosition(pos);
                    break;
                } catch (const OutOfRange&) {
                    std::cout << "Position invalide (hors plateau). Reessayez.\n";
                }
            }
            effectCtx.clearForbiddenPosition();
            display.print(game);
            if (!rules.isValidAndApplyEffect(game, effectCtx)) {
                std::cout << "Mauvaise carte ! " << current.getName() << " est elimine pour cette manche.\n";
                turnManager.eliminateCurrent();
            } else {
                if (effectCtx.mustReplay()) {
                    std::cout << current.getName() << " rejoue immediatement (effet du crabe) !\n";
                    effectCtx.setMustReplay(false);
                } else {
                    turnManager.advance();
                }
            }
        }
        Player* winner = roundManager.findRoundWinner();
        if (winner) {
            roundManager.giveRubiesToWinner(winner);
            std::cout << "\nManche terminee. Gagnant de la manche : " << winner->getName() << "\n";
        } else {
            std::cout << "\nManche terminee sans gagnant unique.\n";
        }
        game.nextRound();
    }
    for (auto& p : game.getPlayers()) {
        p.setDisplayMode(true);
    }
    std::vector<const Player*> ranking;
    for (const auto& p : game.getPlayers()) {
        ranking.push_back(&p);
    }
    std::sort(ranking.begin(), ranking.end(),
              [](const Player* a, const Player* b) {
                  return a->getNRubies() < b->getNRubies();
              });
    std::cout << "\n=== Classement final (du moins riche au plus riche) ===\n";
    for (const Player* p : ranking) {
        std::cout << *p << '\n';
    }
    if (!ranking.empty()) {
        const Player* winner = ranking.back();
        std::cout << "\nGagnant : " << winner->getName()
                  << " avec " << winner->getNRubies() << " rubis.\n";
    }
    std::cout << "\nMerci d'avoir joue !\n";
}

