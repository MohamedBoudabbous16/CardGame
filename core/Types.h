//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#ifndef TYPES_H
#define TYPES_H


//pour le moment je les en anglais
enum class FaceAnimal{
    Crab,
    Penguin,
    Octopus,
    Turtle,
    Walrus

};
enum class FaceBackground{
    Red,
    Green,
    Purple,
    Blue,
    Yellow
};

enum class Side{
    top,
    bottom,
    left,
    right
};
enum class Letter{
    A,
    B,
    C,
    D,
    E
};
enum class Number{
    One = 1,
    Two=2,
    Three=3,
    Four=4,
    Five=5
};

inline int letterToIndex(Letter l) {
    //pour suivre les consignes j'ai essaye d'eliminer les swithcs
    // switch (l) {
    //     case Letter::A: return 0;
    //     case Letter::B: return 1;
    //     case Letter::C: return 2;
    //     case Letter::D: return 3;
    //     case Letter::E: return 4;
    //
    // }
    // return -1;
    return static_cast<int>(l);
}

inline int numberToIndex(Number n) {
    // switch (n) {
    //     case Number::One: return 0;
    //     case Number::Two: return 1;
    //     case Number::Three: return 2;
    //     case Number::Four: return 3;
    //     case Number::Five: return 4;
    //
    // }
    // return -1;
    return static_cast<int>(n) - 1;
}


#endif //TYPES_H
