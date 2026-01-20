//
// Created by Mohamed Boudabbous on 2025-11-18.
//

#include "CardEffectContext.h"
#include "Game.h"
#include "Board.h"
#include "TurnManager.h"

CardEffectContext::CardEffectContext(Game& game, TurnManager& turnManager)
    : game_(game)
    , turnManager_(turnManager)
{
}

//// Acces au jeu et au plateau

Game& CardEffectContext::game() {
    return game_;
}
const Game& CardEffectContext::game() const {
    return game_;
}
Board& CardEffectContext::board() {
    return game_.getBoard();
}
const Board& CardEffectContext::board() const {
    return game_.getBoard();
}
TurnManager& CardEffectContext::turnManager() {
    return turnManager_;
}
const TurnManager& CardEffectContext::turnManager() const {
    return turnManager_;
}

//  Position courante

void CardEffectContext::setCurrentPosition(const Position& pos) {
    currentPos_ = pos;
    hasCurrentPos_ = true;
}
bool CardEffectContext::hasCurrentPosition() const {
    return hasCurrentPos_;
}
const Position& CardEffectContext::currentPosition() const {
    return currentPos_;
}

//  Effet "Crab" (rejouer)

void CardEffectContext::setMustReplay(bool value) {
    mustReplay_ = value;
}

bool CardEffectContext::mustReplay() const {
    return mustReplay_;
}

//  Effet "Walrus" (position interdite)

void CardEffectContext::forbidPosition(const Position& pos) {
    forbiddenPos_ = pos;
    hasForbiddenPos_ = true;
}

bool CardEffectContext::hasForbiddenPosition() const {
    return hasForbiddenPos_;
}

const Position& CardEffectContext::forbiddenPosition() const {
    return forbiddenPos_;
}
void CardEffectContext::clearForbiddenPosition() {
    hasForbiddenPos_ = false;
}

