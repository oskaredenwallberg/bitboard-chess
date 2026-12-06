#ifndef CHESS_GENERATE_H
#define CHESS_GENERATE_H

#include "core/type.h"

// jumping
Bitboard generate_attack_pawn(Square square, uint8_t color);
Bitboard generate_attack_king(Square square);
Bitboard generate_attack_knight(Square square);

// sliding
Bitboard generate_mask_bishop(Square square);
Bitboard generate_mask_rook(Square square);
Bitboard generate_attack_bishop(Square square, Bitboard occupied);
Bitboard generate_attack_rook(Square square, Bitboard occupied);

#endif
