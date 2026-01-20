//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "Card.h"
#include "Exceptions.h"
#include <stdexcept>
//pour convertir les enumerations en char
namespace {
    char animalToChar(FaceAnimal animal) {
      //rappel de l'enum en question
        // enum class FaceAnimal{
        //     Crab,
        //     Penguin,
        //     Octopus,
        //     Turtle,
        //     Walrus
        //
        // };
        //l'ordre correspond a ce qui precede:
        static const char table[] = {'C','P','O','T','W'};
        return table[static_cast<int>(animal)];

    }
    char backgroundToChar(FaceBackground background) {
        //rappel de l'enum en question
        // enum class FaceBackground{
        //     Red,
        //     Green,
        //     Purple,
        //     Blue,
        //     Yellow
        // };
        static const char table[] = {'r','g','p','b','y'};
        return table[static_cast<int>(background)];
    }
}
//rappel ce contructeur est prive : seule les classs amies peuvent creer des  cartes
Card::Card (FaceAnimal animal,FaceBackground background )
    :animal_(animal), background_(background)
{

}

/**
 *acces aune ligne de la representation textuelle d'une carte
 * @param row
 * @return
 */
std::string Card::operator () (int row) const {
    if (row>=getNRows() || row < 0) {
        throw OutOfRange();
    }
    char background = backgroundToChar(background_);
    char animal = animalToChar(animal_);
    std::string line(3,background);//Creation de la ligne de 3 caracteres
    if (row == 1 ) {
        //on met l'aimal à la ligne du milieu
        line[1] =animal;
    }
    return line;

}