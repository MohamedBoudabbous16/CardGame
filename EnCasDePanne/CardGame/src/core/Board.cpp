//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "Board.h"
#include "CardDeck.h"
#include <ostream>

/**
 * convertit (Letter, Number) en des indices
 * OutRange si hors les bornes
 * @param row
 * @param col
 * @param OutRow
 * @param OutCol
 */
void Board::toIndices( const Letter& row,
    const Number& col, int& OutRow, int& OutCol) {
    OutRow = letterToIndex(row);//static_cast<int>(row);
    OutCol = numberToIndex(col);//static_cast<int>(col)-1;
    if (OutRow<0 ||OutRow>=5 ||OutCol<0 || OutCol>=5 ) {
        throw OutOfRange();
    }
}
/**
 * ce constructeur pioche les cartes
 * dans CardDeck et remplit le plateau
 * (2,2) est vide
 */
Board::Board() {
    CardDeck& deck = CardDeck::make_CardDeck();
    // std::cout << "Utilisation de " << deck.id() << std::endl;
    // ca demontre l'usage de l'interface, je le commente pour le moment
    for (int r =0; r<5; ++r) {
        for (int c=0; c < 5; ++c) {
            if (r==2 && c==2) {
                grid_[r][c].card = nullptr;
                grid_[r][c].faceUp = false;
                continue;
            }
            Card* next = deck.getNext();
            if (next == nullptr) {
                throw NoMoreCards();
            }
            grid_[r][c].card = next;
            grid_[r][c].faceUp = false;

        }
    }
    updateDisplay();
}

/**
 *met a jour la représentation textuelle du plateau dans displayLines_
 *chaque carte est représentée dans 3 lignes de cartes
 *Les cartes face visible affichent leur contenu
 *les cartes faces caches sont représentés par des 'z'
 *La case centrale reste vide si aucune carte n'y est presente
 *on ajoute les lettres et les numeros de colonnnes
 */
void Board::updateDisplay() {
    // On augmente la largeur à 27 caractères pour avoir plus d’espace
    // entre les colonnes (par ex. "yyy   zzz   zzz ...").
    for (auto& line : displayLines_) {
        line = std::string(27, ' ');
    }
    //chaque ligne de carte occupe 3 lignes de texte
    for (int r = 0 ; r<5; ++r) {
        int baseLine = r*3;
        for (int c= 0 ;c<5;++c) {
            const Cell& cell = grid_[r][c];

            // Chaque colonne occupe 3 caractères de carte + 3 espaces
            // → décalage de 6 caractères entre colonnes.
            int colOfSet = c*6;

            if (cell.card && cell.faceUp) {
                for (int k =0; k<3; ++k) {
                    std::string rowStr  = (*cell.card)(k);
                    for (int x=0; x<3;++x) {
                        displayLines_[baseLine + k][colOfSet + x] = rowStr[x];
                    }
                }
            }else if (cell.card) {
                for (int k = 0; k < 3; ++k) {
                    for (int x=0; x<3;++x) {
                        displayLines_[baseLine + k][colOfSet + x] = 'z';
                    }
                }
            }else {
                //trou central

            }
        }
        //a enlever (confirme avec test)
        //char rowLetter = static_cast<char>('A' + r);
        //displayLines_[baseLine + 1][0] = rowLetter;

    }
    //a enlever (confirme avec test)
    for (int c = 0; c < 5; ++c) {
        int colOffset = c * 6 + 1;
        displayLines_[18][colOffset] = static_cast<char>('1' + c);
    }
}


/**
 *surcharge de l'operateur d'insertion afin d'afficher le plateu
 *affiche les 5 rangees du plateu, chaque carte sur 3 lignes de texte
 *La lettre de la rangee (A-E) est affciher à gauche de la ligne centrale
 *de chaque rangee
 *Les numeors de colonnes sont affiches sous le plateau
 * @param os
 * @param board
 * @return le flux de sortie modifie
 */

std::ostream& operator<<(std::ostream& os, const Board& board) {
    // Pour chaque rangee de cartes
    for (int r = 0; r < 5; ++r) {
        int baseLine = r * 3;
        for (int k = 0; k < 3; ++k) {
            int lineIndex = baseLine + k;
            // Lettre de la rangee seulement sur la ligne centrale
            char rowLabel = (k == 1) ? static_cast<char>('A' + r) : ' ';
            os << rowLabel << ' ' << board.displayLines_[lineIndex] << '\n';
        }
    }
    // Ligne des numeros sous le plateau (1..5)
    // ligne : 2 carcteres+espace +27 colonnes du plateau
    std::string numberLine(2 + 27, ' '); //2+19
    for (int c = 0; c < 5; ++c) {
        int colOffset = c * 6 + 1; // centre approximatif de la carte // c * 4 + 1
        numberLine[2 + colOffset] = static_cast<char>('1' + c);
    }
    os << numberLine << '\n';
    return os;
}

/**
 * indique si la czrte à la psotion donnée est face visible
 * @param row lettre de la ligne
 * @param col numero de la colonne
 * @return true si carte visible
 * @return false  sinon
 * @throw OutOfRange si la case ne contient pas de carte
 */
bool Board::isFaceUp(const Letter& row, const Number& col) const {
    int r,c;
    toIndices(row, col, r,c);
    const Cell& cell = grid_[r][c];
    if (!cell.card) {
       throw OutOfRange();
    }
    return cell.faceUp;
}

/**
 * retourne une carte a une position donnee en face visible
 * @param row lettre de la ligne
 * @param col numero de la colonne
 * @return true  si l'état es modifie
 * @return false  sinon
 * * @throw OutOfRange si la case ne contient pas de carte
 */
bool Board::turnFaceUp(const Letter& row, const Number& col) {
    int r,c;
    toIndices(row, col, r,c);
     Cell& cell = grid_[r][c];
    if (!cell.card) {
        throw OutOfRange();
    }
    if (cell.faceUp) {//val
        return false;
    }
    cell.faceUp = true;
    updateDisplay();
    return true;

}

/**
 * retourne une carte a une position donnee en face cache
 * @param row lettre de la ligne
 * @param col numero de la colonne
 * @return true  si l'état es modifie
 * @return false  sinon
 * @throw OutOfRange si la case ne contient pas de carte
 */
bool Board::turnFaceDown(const Letter& row, const Number& col) {
    int r,c;
    toIndices(row, col, r,c);
    //bool val = isFaceUp(row,col);
    Cell& cell = grid_[r][c];
    if (!cell.card) {
        throw OutOfRange();
    }
    if (!cell.faceUp) {//val
        return false;
    }
    cell.faceUp = false;
    updateDisplay();
    return true;

}

/**
 * Retourne un pointeur vers la carte situee a la position donnee (version non const)
 * @param row
 * @param col
 * @return Card* pointeur vers la carte a la postion donnee
 *  @throw OutOfRange si la case ne contient pas de carte
 */
Card* Board::getCard(const Letter& row , const Number& col) {
    int r,c;
    toIndices(row, col, r,c);
    Cell& cell = grid_[r][c];
    Card* ptr;
    if (!cell.card) {
        throw OutOfRange();
    }
    ptr = cell.card;
    return ptr;
}
/**
 * Retourne un pointeur vers la carte situee a la position donnee (version  const)
 * @param row
 * @param col
 * @return Card* pointeur sconstant vers la carte a la postion donnee
 *  @throw OutOfRange si la case ne contient pas de carte
 */
const Card* Board::getCard(const Letter& row , const Number& col) const {
    int r,c;
    toIndices(row, col, r,c);
    const Cell& cell = grid_[r][c];
    if (!cell.card) {
        throw OutOfRange();
    }
    return cell.card;
}


/**
 * place une nouvelle carte dans la case specifiee
 * la case doit contenir deja une carte
 * ne doit pas etre la case vide du centre
 * @param row
 * @param col
 * @param card
 * @throw OutOfRange si la case ne contient pas de carte
 */
void Board::setCard( const Letter& row, const Number& col, Card* card) {
    int r,c;
    toIndices(row, col, r,c);
    Cell& cell = grid_[r][c];
    if (!cell.card) {
        throw OutOfRange();
    }
    cell.card=card;
    updateDisplay();
}

/**
 * mets toutes les cartes du plateu face cachee
 * les cartes face visible sont modifies, la case centrale est ignoree.
 * La representation textuell du tableu est ensuite mise a jour
 */
void Board::allFacesDown(){
    int r,c;
    for (r=0; r<5; ++r){
        for (c=0; c<5; ++c){
            Cell& cell = grid_[r][c];
            if (!cell.faceUp) {
                continue;
            }
            cell.faceUp=false;
        }
    }
    updateDisplay();
}
