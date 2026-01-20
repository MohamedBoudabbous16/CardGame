//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef RUBIS_H
#define RUBIS_H

#include <iosfwd>

class RubisDeck;
class Rubis {
public:
    operator int() const {
        return value_;
    }
private:
    int value_;
    explicit Rubis(int value);

    friend class RubisDeck;
    friend std::ostream& operator<<(std::ostream& os,const Rubis& r);
};

std::ostream& operator<<(std::ostream& os, const Rubis& r);

#endif //RUBIS_H
