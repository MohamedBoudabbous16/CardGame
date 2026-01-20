// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef EXPERTDISPLAY_H
#define EXPERTDISPLAY_H

#include <iosfwd>
#include "DisplayStrategy.h"

class ExpertDisplay : public DisplayStrategy {
public:
    explicit ExpertDisplay(std::ostream& os);
    // Affiche  les cartes visibles et leurs positions
    void print(const Game& game) const override;
private:
    std::ostream& out_;
};

#endif //EXPERTDISPLAY_H
