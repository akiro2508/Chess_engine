#pragma once
#include "types.hpp"
#include "piece.hpp"

extern std::vector <U64> possible_moves_bishop_white;
extern std::vector <U64> possible_moves_bishop_black;
extern std::vector <U64> possible_moves_rook_white;
extern std::vector <U64> possible_moves_rook_black;
extern std::vector <U64> possible_moves_queen_white;
extern std::vector <U64> possible_moves_queen_black;
extern std::vector <U64> possible_moves_pawn_white;
extern std::vector <U64> possible_moves_pawn_black;
extern std::vector <U64> possible_moves_knight_white;
extern std::vector <U64> possible_moves_knight_black;
extern std::vector <U64> possible_moves_king_white;
extern std::vector <U64> possible_moves_king_black;

extern std::map <U64, int> count_moves_pawn_white;
extern std::map <U64, int> count_moves_pawn_black;

void init_cnt_moves_pawn(Piece &white_p, Piece &black_p);

U64 delete_pos_bishop(Piece &white_p, Piece &black_p, int square_pos, U64 actual_moves_bishop, bool color, bool through_king);
void check_pos_white_bishop(Piece &white_p, Piece &black_p);
void check_pos_black_bishop(Piece &white_p, Piece &black_p);

U64 delete_pos_rook(Piece &white_p, Piece &black_p, int square_pos, U64 actual_moves_bishop, bool color, bool through_king);
void check_pos_white_rook(Piece &white_p, Piece &black_p);
void check_pos_black_rook(Piece &white_p, Piece &black_p);

U64 delete_pos_queen(Piece &white_p, Piece &black_p, int square_pos, U64 actual_moves_bishop, bool color, bool through_king);
void check_pos_white_queen(Piece &white_p, Piece &black_p);
void check_pos_black_queen(Piece &white_p, Piece &black_p);

void check_pos_pawn(Piece &white_p, Piece &black_p);

void check_pos_knight(Piece &white_p, Piece &black_p);

void check_pos_king(Piece &white_p, Piece &black_p);

U64 in_check(Piece &white_p, Piece &black_p, int cur_square, bool color);