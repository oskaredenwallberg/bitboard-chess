#include <stdio.h>
#include <assert.h>
#include <inttypes.h>

#include "core/type.h"
#include "core/mask.h"
#include "core/move.h"
#include "core/position.h"
#include "core/bitop.h"

#include "engine/attack/generate.h"
#include "engine/attack/jumping.h"
#include "engine/attack/sliding.h"

#include "utils/boardio.h"

// board indices
// 8    0  1  2  3  4  5  6  7
// 7    8  9 10 11 12 13 14 15
// 6   16 17 18 19 20 21 22 23
// 5   24 25 26 27 28 29 30 31
// 4   32 33 34 35 36 37 38 39
// 3   40 41 42 43 44 45 46 47
// 2   48 49 50 51 52 53 54 55
// 1   56 57 58 59 60 61 62 63
//
//     1A 2B 3C 4D 5E 6F 7G 8H

// A8 B8 C8 D8 E8 F8 G8 H8
// A7 B7 C7 D7 E7 F7 G7 H7
// A6 B6 C6 D6 E6 F6 G6 H6
// A5 B5 C5 D5 E5 F5 G5 H5
// A4 B4 C4 D4 E4 F4 G4 H4
// A3 B3 C3 D3 E3 F3 G3 H3
// A2 B2 C2 D2 E2 F2 G2 H2
// A1 B1 C1 D1 E1 F1 G1 H1 NO_SQUARE

// rook relevant bit counts
// 12 11 11 11 11 11 11 12
// 11 10 10 10 10 10 10 11
// 11 10 10 10 10 10 10 11
// 11 10 10 10 10 10 10 11
// 11 10 10 10 10 10 10 11
// 11 10 10 10 10 10 10 11
// 11 10 10 10 10 10 10 11
// 12 11 11 11 11 11 11 12

// bishop relevant bit counts
//  6  5  5  5  5  5  5  6
//  5  5  5  5  5  5  5  5
//  5  5  7  7  7  7  5  5
//  5  5  7  9  9  7  5  5
//  5  5  7  9  9  7  5  5
//  5  5  7  7  7  7  5  5
//  5  5  5  5  5  5  5  5
//  6  5  5  5  5  5  5  6

// TODO
// 1. Pseudo-legal move generation.  <--
// 2. Square attack detection and king safety.
// 3. Move reversal (unmake).
// 4. Legal move generation.
// 5. Perft testing and benchmarking.

static const char fen_start[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";  // 57 long
// static const char fen_w_enp[] = "rnbqkbnr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 1";
// static const char fen_b_enp[] = "rnbqkbnr/ppp1pppp/8/8/3pP3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1";
static const char fen_castle[] = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";

int main() {
    init_jumping();
    init_sliding();

    Position position = parse_fen(fen_castle);
    print_board(&position);
    // position_move(&position, move_encode(E1, E2, MOVE_ORDINARY, NO_PROMOTION));
    // position_move(&position, move_encode(E8, E7, MOVE_ORDINARY, NO_PROMOTION));
    // print_board(&position);
    print_moves(&position, E1);
    
    // Move move;

    // move = move_encode(E7, E2, MOVE_ORDINARY, NO_PROMOTION);
    // position_move(&position, move);
    // print_board(&position);
    
    // move = move_encode(E1, C1, MOVE_CASTLING, NO_PROMOTION);
    // position_move(&position, move);
    // print_board(&position);
    
    return 0;
}

// and &
// 0 0 0
// 0 1 0
// 1 0 0
// 1 1 1

// or |
// 0 0 0
// 0 1 1
// 1 0 1
// 1 1 1

// xor ^
// 0 0 0
// 0 1 1
// 1 0 1
// 1 1 0


// Bitboard pieces[6] = {
//     0b0000000011111111000000000000000000000000000000001111111100000000ULL,  // p
//     0b0100001000000000000000000000000000000000000000000000000001000010ULL,  // n
//     0b0010010000000000000000000000000000000000000000000000000000100100ULL,  // b
//     0b1000000100000000000000000000000000000000000000000000000010000001ULL,  // r
//     0b0000100000000000000000000000000000000000000000000000000000001000ULL,  // q
//     0b0001000000000000000000000000000000000000000000000000000000010000ULL,  // k
// };

// Bitboard colors[2] = {
//     0b1111111111111111000000000000000000000000000000000000000000000000ULL,  // W
//     0b0000000000000000000000000000000000000000000000001111111111111111ULL,  // B
// };

// for (uint8_t file = FILE_A; file <= FILE_H; file++) {
//     for (uint8_t rank = RANK_8; rank <= RANK_1; rank++) {
//         Square square = square_at(file, rank);
//         printf("%i ", bit_cnt(generate_mask_rook(square)));
//         // printf("%i ", bit_cnt(generate_mask_bishop(square)));
//     }
//     printf("\n");
// }
