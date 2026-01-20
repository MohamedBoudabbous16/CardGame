//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef PLAYER_H
#define PLAYER_H


#include <string>
#include <iosfwd>

#include "Identifiable.h"
#include "Types.h"
#include "Rubis.h"




class Player : public Identifiable {
public:
    Player(const std::string& name, Side side);

    std::string getName() const;
    void setActive(bool active);
    void setSide(Side side);
    bool isActive() const;
    int getNRubies() const;
    void addRubis(const Rubis&);

    void setDisplayMode(bool endOfGame);
    Side getSide() const;
    // implementation de Identifiable
    std::string id() const override {
        return name_;
    }
    friend std::ostream& operator<<(std::ostream& os, const Player& player);
private:
    std::string name_;
    Side side_;
    int rubies_ = 0;
    bool active_ = true;
    bool endOfGameMode_=false;
    static const char* sideToString(Side side);


};



#endif //PLAYER_H
