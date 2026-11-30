#pragma once
#include "types.hpp"
#include "piece.hpp"

U64 delete_pos_bishop(int square_pos, U64 actual_moves_bishop);
U64 check_pos_white_bishop(Piece &white_p);