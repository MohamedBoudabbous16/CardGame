//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef NORMALDISPLAY_H
#define NORMALDISPLAY_H
#include <iosfwd>

#include "DisplayStrategy.h"


class NormalDisplay : public DisplayStrategy {
public:
    //NormalDisplay() = default;
    explicit NormalDisplay(std::ostream& os);
    // Affiche  le jeu avec l’opérateur <<
    void print(const Game& game) const override;
private:
    std::ostream& out_;
};



#endif
