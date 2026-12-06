#include "core/type.h"

#include "engine/attack/pext.h"
// #include "engine/attack/magic.h"     // TO BE IMPLEMENTED
// #include "engine/attack/hyperbola.h" // -//-
#include "engine/attack/sliding.h"


void init_sliding(void) {
    pext_init_sliding();
}

Bitboard attack_bishop(Square square, Bitboard occupied) {
    return pext_attack_bishop(square, occupied);
}

Bitboard attack_rook(Square square, Bitboard occupied) {
    return pext_attack_rook(square, occupied);
}

Bitboard attack_queen(Square square, Bitboard occupied) {
    return attack_bishop(square, occupied) | attack_rook(square, occupied);
}
