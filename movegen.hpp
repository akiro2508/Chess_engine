#pragma once
#include "types.hpp"
#include "piece.hpp"

extern std::vector <U64> possible_moves_bishop_white(64);
extern std::vector <U64> possible_moves_bishop_black(64);
extern std::vector <U64> possible_moves_rook_white(64);
extern std::vector <U64> possible_moves_rook_black(64);
extern std::vector <U64> possible_moves_queen_white(64);
extern std::vector <U64> possible_moves_queen_black(64);
extern std::vector <U64> possible_moves_pawn_white(64);
extern std::vector <U64> possible_moves_pawn_black(64);
extern std::vector <U64> possible_moves_knight_white(64);
extern std::vector <U64> possible_moves_knight_black(64);
extern std::vector <U64> possible_moves_king_white(64);
extern std::vector <U64> possible_moves_king_black(64);

extern std::map <U64, int> count_moves_pawn_white;
extern std::map <U64, int> count_moves_pawn_black;

U64 delete_pos_bishop(int square_pos, U64 actual_moves_bishop, int color);
void check_pos_white_bishop(Piece &white_p);
void check_pos_black_bishop(Piece &black_p);

U64 delete_pos_rook(int square_pos, U64 actual_moves_bishop, int color);
void check_pos_white_rook(Piece &white_p);
void check_pos_black_rook(Piece &black_p);

U64 delete_pos_queen(int square_pos, U64 actual_moves_bishop, int color);
void check_pos_white_queen(Piece &white_p);
void check_pos_black_queen(Piece &black_p);

void check_pos_pawn(Piece &white_p, Piece &black_p);
void check_pos_knight(Piece &white_p, Piece &black_p);
void check_pos_king(Piece &white_p, Piece &black_p);

