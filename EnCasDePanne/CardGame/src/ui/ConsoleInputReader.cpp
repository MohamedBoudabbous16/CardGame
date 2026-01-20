//
// Created by Mohamed Boudabbous on 2025-11-22.
//

#include "ConsoleInputReader.h"
#include <iostream>
#include <limits>
#include <cctype>
int ConsoleInputReader::askNumberOfPlayers() const {
    int n = 0;
    while (true) {
        std::cout << "Nombre de joueurs (2-4) : ";
        if (std::cin >> n && n >= 2 && n <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return n;
        }
        std::cout << "Entree invalide. Veuillez entrer un nombre entre 2 et 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
std::string ConsoleInputReader::askPlayerName(int playerIndex) const {
    std::string name;
    std::cout << "Nom du joueur " << playerIndex << " : ";
    std::getline(std::cin, name);
    while (name.empty()) {
        std::cout << "Le nom ne peut pas etre vide. Reessayez : ";
        std::getline(std::cin, name);
    }
    return name;
}

Side ConsoleInputReader::askPlayerSide(int playerIndex) const {
    while (true) {
        std::cout << "Cote du joueur " << playerIndex
                  << " (t=top, b=bottom, l=left, r=right) : ";
        char c;
        if (!(std::cin >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (c) {
            case 't': return Side::top;
            case 'b': return Side::bottom;
            case 'l': return Side::left;
            case 'r': return Side::right;
            default:
                std::cout << "Entree invalide. Reessayez.\n";
        }
    }
}

Position ConsoleInputReader::askPosition() const {
    while (true) {
        std::cout << "Entrez une position (ex: A1, D3) : ";
        std::string input;
        if (!(std::cin >> input)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (input.size() != 2) {
            std::cout << "Format invalide. Utilisez une lettre A..E et un chiffre 1..5.\n";
            continue;
        }

        char rowChar = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));
        char colChar = input[1];

        if (rowChar < 'A' || rowChar > 'E' ||
            colChar < '1' || colChar > '5') {
            std::cout << "Position invalide (hors A1..E5). Reessayez.\n";
            continue;
            }

        Letter row = static_cast<Letter>(rowChar - 'A');
        Number col = static_cast<Number>(colChar - '0');

        return Position(row, col);
    }
}