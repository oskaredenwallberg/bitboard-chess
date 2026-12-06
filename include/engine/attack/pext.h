#ifndef CHESS_PEXT_H
#define CHESS_PEXT_H

#include "core/type.h"

void pext_init_sliding(void);

Bitboard pext_attack_rook(Square square, Bitboard occupied);
Bitboard pext_attack_bishop(Square square, Bitboard occupied);

#endif
