//
// Created by Mohamed Boudabbous on 2025-11-28.
//

// Identifiable.h
#ifndef IDENTIFIABLE_H
#define IDENTIFIABLE_H

#include <string>

//Interface rajoutee pour démontrer l'usage de l'heritage multiple
class Identifiable {
public:
    virtual ~Identifiable() = default;

    // retourne un identifiant textuel de l'objet
    virtual std::string id() const = 0;
};

#endif // IDENTIFIABLE_H

