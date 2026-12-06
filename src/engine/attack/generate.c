#include "core/type.h"
#include "core/mask.h"
#include "core/bitop.h"
#include "engine/attack/generate.h"


Bitboard generate_attack_pawn(Square square, uint8_t color) {
    Bitboard pawn = 0b1ULL << square;

    Bitboard attack = (color == BLACK) 
        ? (pawn << 9) | (pawn << 7)
        : (pawn >> 9) | (pawn >> 7);

    if (file(square) == FILE_A)
        attack &= BOARD_EMPTY_GH;

    if (file(square) == FILE_H)
        attack &= BOARD_EMPTY_AB;

    return attack;
}

Bitboard generate_attack_king(Square square) {
    Bitboard king   = 0b1ULL << square;
    Bitboard attack = BOARD_EMPTY;

    attack |= king >> 9;
    attack |= king >> 8;
    attack |= king >> 7;
    attack |= king >> 1;
    attack |= king << 1;
    attack |= king << 7;
    attack |= king << 8;
    attack |= king << 9;

    if (file(square) == FILE_A)
        attack &= BOARD_EMPTY_GH;

    if (file(square) == FILE_H)
        attack &= BOARD_EMPTY_AB;

    return attack;
}

Bitboard generate_attack_knight(Square square) {
    Bitboard knight = 0b1ULL << square;
    Bitboard attack = BOARD_EMPTY;

    attack |= knight >> 17;
    attack |= knight >> 15;
    attack |= knight >> 10;
    attack |= knight >>  6;
    attack |= knight <<  6;
    attack |= knight << 10;
    attack |= knight << 15;
    attack |= knight << 17;

    if (file(square) <= FILE_B)
        attack &= BOARD_EMPTY_GH;

    if (file(square) >= FILE_G)
        attack &= BOARD_EMPTY_AB;

    return attack;
}


Bitboard generate_mask_bishop(Square square) {
    int offset_diag =     rank(square) - file(square);
    int offset_anti = 7 - rank(square) - file(square);

    Bitboard diag = (offset_diag < 0)
        ? (BOARD_DIAGL >> -offset_diag * 8)
        : (BOARD_DIAGL <<  offset_diag * 8);

    Bitboard anti = (offset_anti < 0)
        ? (BOARD_DIAGR << -offset_anti * 8)
        : (BOARD_DIAGR >>  offset_anti * 8);

    return bit_clr((diag | anti) & ~BOARD_EDGE, square);
}

Bitboard generate_mask_rook(Square square) {
    Bitboard path_file = BOARD_FILE_A << file(square);
    Bitboard path_rank = BOARD_RANK_8 << rank(square) * 8;

    path_file &= ~(BOARD_RANK_1 | BOARD_RANK_8);
    path_rank &= ~(BOARD_FILE_A | BOARD_FILE_H);
    
    return bit_clr(path_file | path_rank, square);
}

static Bitboard generate_ray(Square square, Bitboard occupied, int dr, int df) {
    Bitboard attack = BOARD_EMPTY;
    int r = rank(square) + dr;
    int f = file(square) + df;

    while (r >= 0 && r < 8 && f >= 0 && f < 8) {
        Square target = square_at(f, r);
        attack = bit_set(attack, target);

        if (bit_get(occupied, target))
            break;

        r += dr;
        f += df;
    }
    return attack;
}

Bitboard generate_attack_rook(Square square, Bitboard occupied) {
    return generate_ray(square, occupied, -1,  0) |
           generate_ray(square, occupied,  1,  0) |
           generate_ray(square, occupied,  0, -1) |
           generate_ray(square, occupied,  0,  1);
}

Bitboard generate_attack_bishop(Square square, Bitboard occupied) {
    return generate_ray(square, occupied, -1, -1) |
           generate_ray(square, occupied, -1,  1) |
           generate_ray(square, occupied,  1, -1) |
           generate_ray(square, occupied,  1,  1);
}
