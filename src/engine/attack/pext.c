#include "core/type.h"
#include "core/mask.h"
#include "core/bitop.h"

#include "engine/attack/generate.h"
#include "engine/attack/pext.h"


static inline Bitboard pext(Bitboard sparse, Bitboard mask) {  // Parallel Bits Extract (PEXT)
    Bitboard packed = BOARD_EMPTY;

    for (int c = 0; mask != BOARD_EMPTY; c++) {
        Bitboard lsb = mask & -mask;
        packed |= (Bitboard)((lsb & sparse) != 0) << c;
        mask = lsb_clr(mask);
    }

    return packed;
}

static inline Bitboard pdep(Bitboard packed, Bitboard mask) {  // Parallel Bits Deposit (PDEP)
    Bitboard sparse = BOARD_EMPTY;

    for (int c = 0; mask != BOARD_EMPTY; c++) {
        Bitboard lsb = mask & -mask;
        sparse |= lsb & -(Bitboard)bit_get(packed, c);
        mask = lsb_clr(mask);
    }

    return sparse;
}


static Bitboard mask_bishop[64];
static Bitboard mask_rook[64];

static Bitboard table_bishop[64][512];
static Bitboard table_rook[64][4096];

void pext_init_sliding(void) {
    for (Square square = A8; square <= H1; square++) {
        mask_bishop[square] = generate_mask_bishop(square);
        mask_rook[square]   = generate_mask_rook(square);

        int n_bishop = 0b1 << bit_cnt(mask_bishop[square]);
        int n_rook   = 0b1 << bit_cnt(mask_rook[square]);
        
        for (int index = 0; index < n_bishop; index++) {
            Bitboard occupied = pdep(index, mask_bishop[square]);
            table_bishop[square][index] = generate_attack_bishop(square, occupied);
        }
        
        for (int index = 0; index < n_rook; index++) {
            Bitboard occupied = pdep(index, mask_rook[square]);
            table_rook[square][index] = generate_attack_rook(square, occupied);
        }
    }
}

Bitboard pext_attack_bishop(Square square, Bitboard occupied) {
    return table_bishop[square][pext(occupied, mask_bishop[square])];
}

Bitboard pext_attack_rook(Square square, Bitboard occupied) {
    return table_rook[square][pext(occupied, mask_rook[square])];
}
