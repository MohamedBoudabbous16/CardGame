// Created by Mohamed Boudabbous on 2025-11-18.
//

#include <iostream>
#include <limits>
#include "Tests/TestsModesJeu.h"
#include "ConsoleApp.h"
#include "DisplayMode.h"

int main() {
    std::cout << "=== Memoarr! (version console) ===\n\n";
    int choice = 0;
    std::cout << "Choisir le mode :\n";
    std::cout << "  1) Mode normal (regles de base, grille complete)\n";
    std::cout << "  2) Mode expert (regles de base, affichage expert)\n";
    std::cout << "  3) Mode expert + regles expertes (effets de cartes)\n";
    std::cout << "  4) Mode normal + regles expertes (effets de cartes)\n";
    std::cout << "  5) ou Lancer les tests automatiques ils se trouvent dans le package Tests\n";
    std::cout << "Votre choix (1-5) : ";
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 1;
    } else {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    if (choice == 5) {
        std::cout << "\n=== Lancement des tests automatiques des trois modes de jeu ===\n";
        runTestsModesJeu();
        std::cout << "\n=== Fin des tests automatiques ===\n";
        return 0;
    }
    DisplayMode mode;
    if (choice == 2) {
        mode = DisplayMode::Expert;
    } else if (choice == 3) {
        mode = DisplayMode::ExpertRules;
    } else if (choice == 4) {
        mode = DisplayMode::ExpertRulesNormal;
    } else {
        mode = DisplayMode::Normal;
    }
    ConsoleApp app;
    try {
        if (mode == DisplayMode::Normal) {
            app.runNormalDisplay();
        } else if (mode == DisplayMode::Expert) {
            app.runExpertDisplay();
        } else if (mode == DisplayMode::ExpertRules) {
            app.runExpertRulesDisplay();
        } else { // DisplayMode::ExpertRulesNormal
            app.runExpertRulesNormalDisplay();
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur fatale : " << e.what() << '\n';
        return 1;
    }
    return 0;
}
