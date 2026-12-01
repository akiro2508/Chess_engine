#pragma once
#include "types.hpp"
#include "piece.hpp"

extern U64 possible_moves_bishop[64];
extern U64 possible_moves_rook[64];
extern U64 possible_move_queen[64];
extern U64 possible_moves_bishop_black[64];
extern U64 possible_moves_rook_black[64];
extern U64 possible_move_queen_black[64];

U64 delete_pos_bishop(int square_pos, U64 actual_moves_bishop);
void check_pos_white_bishop(Piece &white_p);
void check_pos_black_bishop(Piece &black_p);

U64 delete_pos_rook(int square_pos, U64 actual_moves_bishop);
void check_pos_white_rook(Piece &white_p);
void check_pos_black_rook(Piece &black_p);

U64 delete_pos_queen(int square_pos, U64 actual_moves_bishop);
void check_pos_white_queen(Piece &white_p);
void check_pos_black_queen(Piece &black_p);