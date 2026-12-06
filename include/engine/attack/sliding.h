#ifndef CHESS_SLIDING_H
#define CHESS_SLIDING_H

#include "core/type.h"

void init_sliding(void);

Bitboard attack_bishop(Square square, Bitboard occupied);
Bitboard attack_rook(Square square, Bitboard occupied);
Bitboard attack_queen(Square square, Bitboard occupied);

#endif
