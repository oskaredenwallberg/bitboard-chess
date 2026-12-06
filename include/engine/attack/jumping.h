#ifndef CHESS_JUMPING_H
#define CHESS_JUMPING_H

#include "core/type.h"

void init_jumping(void);

Bitboard attack_pawn(Square square, uint8_t color);
Bitboard attack_knight(Square square);
Bitboard attack_king(Square square);

#endif
