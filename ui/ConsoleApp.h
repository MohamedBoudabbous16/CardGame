// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef CONSOLEAPP_H
#define CONSOLEAPP_H

class ConsoleApp {
public:
    ConsoleApp() = default;
    // Mode normal : regles de base et affichage complet du plateau
    void runNormalDisplay();
    // Mode expert : regles de base et affichage des cartes visibles uniquement
    void runExpertDisplay();
    // Mode expert + regles expertes : effets de cartes + affichage expert
    void runExpertRulesDisplay();
    // affichage normale mais regles expertes
    void runExpertRulesNormalDisplay();
};

#endif // CONSOLEAPP_H
