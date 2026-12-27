#pragma once
#include "types.hpp"

class Piece{
public:
    U64 King = 0;
    U64 Queen = 0;
    U64 Rook = 0;
    U64 Bishop = 0;
    U64 Knight = 0;
    U64 Pawn = 0;
    bool get_bit(int square, U64 &select_p){
       return (select_p & (1ULL << square)); 
    }
    void add_bit(int square, U64 &select_p){
        select_p |= (1ULL << square);
    }
    void del_bit(int square, U64 &select_p){
        (get_bit(square, select_p)) ? select_p ^= (1ULL << square) : 0ULL;
    }
};

void board_start_positions(Piece &white_p, Piece &black_p);

U64 get_white_occupancy(Piece &white_p);
U64 get_black_occupancy(Piece &black_p);
U64 get_both_occupancy(Piece &white_p, Piece &black_p);

void update_all_occupancy(Piece &white_p, Piece &black_p);

void update_moves_pieces(Piece &white_p, Piece &black_p);

U64* define_white_piece(Piece &white_p, int cur_square);
U64* define_black_piece(Piece &black_p, int cur_square);

std::vector <U64> define_piece_PMW(Piece &white_p, U64 defined_piece);
std::vector <U64> define_piece_PMB(Piece &black_p, U64 defined_piece);

bool make_move_white(Piece &white_p, Piece &black_p, int cur_square, int next_square, U64 in_check);
bool make_move_black(Piece &white_p, Piece &black_p, int cur_square, int next_square, U64 in_check);

extern U64 bitboards[3];
void bitboard(U64 board);
