#include "core/type.h"
#include "core/bitop.h"

#include "engine/attack/generate.h"
#include "engine/attack/jumping.h"


static Bitboard table_pawn[2][64];
static Bitboard table_king[64];
static Bitboard table_knight[64];

void init_jumping(void) {
    for (Square square = A8; square <= H1; square++) {
        table_pawn[BLACK][square] = generate_attack_pawn(square, BLACK);
        table_pawn[WHITE][square] = generate_attack_pawn(square, WHITE);
        table_king[square]        = generate_attack_king(square);
        table_knight[square]      = generate_attack_knight(square);
    }
}

Bitboard attack_pawn(Square square, uint8_t color) {
    return table_pawn[color][square];
}

Bitboard attack_king(Square square) {
    return table_king[square];
}

Bitboard attack_knight(Square square) {
    return table_knight[square];
}
