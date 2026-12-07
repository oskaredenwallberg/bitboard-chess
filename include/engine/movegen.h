#ifndef CHESS_MOVEGEN_H
#define CHESS_MOVEGEN_H

#include "core/type.h"
#include "core/position.h"

void generate_pseudolegal(const Position *position, MoveList *movelist);

#endif
