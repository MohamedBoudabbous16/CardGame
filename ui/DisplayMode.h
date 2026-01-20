// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef DISPLAYMODE_H
#define DISPLAYMODE_H

// Mode d'affichage de la grille :
//  - Normal  : plateau complet (NormalDisplay)
//  - Expert  : seulement les cartes visibles + positions (ExpertDisplay)
enum class DisplayMode {
    Normal, // regles de base, affichage normal
    Expert,// regles de base, affichage expert
    ExpertRules,// regles expertes, affichage expert
    ExpertRulesNormal// regles expertes, affichage normal
};

#endif // DISPLAYMODE_H
