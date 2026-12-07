#include <assert.h>

#include "core/type.h"
#include "core/move.h"
#include "core/mask.h"
#include "core/bitop.h"
#include "core/position.h"
#include "engine/attack/jumping.h"
#include "engine/attack/sliding.h"


static inline void movelist_add(MoveList *movelist, Move move) {
    assert(movelist->count < MAX_MOVES);
    movelist->moves[movelist->count] = move;
    movelist->count++;
}

static void generate_moves_knight(const Position *position, MoveList *movelist) {
    Bitboard ally    = position->colors[position->side];
    Bitboard knights = position->pieces[KNIGHT] & ally;

    while (knights) {
        Square source = lsb_pop(&knights);
        Bitboard attack = attack_knight(source) & ~ally;

        while (attack) {
            Square target = lsb_pop(&attack);
            movelist_add(movelist, move_encode(source, target, MOVE_ORDINARY, NO_PROMOTION));
        }
    }
}

static void generate_moves_king(const Position *position, MoveList *movelist) {
    Bitboard ally = position->colors[position->side];
    Bitboard king = position->pieces[KING] & ally;
    assert(bit_cnt(king) == 1);

    // add castling moves as well

    Square source = lsb_idx(king);
    Bitboard attack = attack_king(source) & ~ally;

    while (attack) {
        Square target = lsb_pop(&attack);
        movelist_add(movelist, move_encode(source, target, MOVE_ORDINARY, NO_PROMOTION));
    }
}

static void generate_moves_pawn(const Position *position, MoveList *movelist) {
    uint8_t side = position->side;
    uint8_t rank_start     = (side == WHITE) ? RANK_2 : RANK_7;
    uint8_t rank_promotion = (side == WHITE) ? RANK_8 : RANK_1;
    Bitboard ally  = position->colors[side];
    Bitboard enemy = position->colors[side ^ 0b1];
    Bitboard empty = ~(ally | enemy);
    Bitboard pawns = position->pieces[PAWN] & ally;

    Bitboard en_passant = (position->en_passant == NO_SQUARE)
        ? BOARD_EMPTY
        : bit_set(BOARD_EMPTY, position->en_passant);

    while (pawns) {
        Square source = lsb_pop(&pawns);
        Bitboard pawn = bit_set(BOARD_EMPTY, source);

        Bitboard forward1 = (side == WHITE)
            ? (pawn >> 8) & empty
            : (pawn << 8) & empty;

        Bitboard forward2 = (side == WHITE)
            ? (forward1 >> 8) & empty & -(Bitboard)(rank(source) == rank_start)
            : (forward1 << 8) & empty & -(Bitboard)(rank(source) == rank_start);

        Bitboard attack = attack_pawn(source, side) & (enemy | en_passant);

        Bitboard targets = forward1 | forward2 | attack;

        while (targets) {
            Square target = lsb_pop(&targets);

            if (target == position->en_passant) {
                movelist_add(movelist, move_encode(source, target, MOVE_ENPASSANT, NO_PROMOTION));
                continue;
            }
            
            if (rank(target) == rank_promotion) {
                movelist_add(movelist, move_encode(source, target, MOVE_PROMOTION, PROMOTION_KNIGHT));
                movelist_add(movelist, move_encode(source, target, MOVE_PROMOTION, PROMOTION_BISHOP));
                movelist_add(movelist, move_encode(source, target, MOVE_PROMOTION, PROMOTION_ROOK));
                movelist_add(movelist, move_encode(source, target, MOVE_PROMOTION, PROMOTION_QUEEN));
                continue;
            }

            movelist_add(movelist, move_encode(source, target, MOVE_ORDINARY, NO_PROMOTION));
        }
    }
}


void generate_pseudolegal(const Position *position, MoveList *movelist) {
    movelist->count = 0;

    // jumping moves
    generate_moves_pawn(position, movelist);
    generate_moves_king(position, movelist);
    generate_moves_knight(position, movelist);

    // sliding moves

}
