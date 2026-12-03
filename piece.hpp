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

extern U64 bitboards[3];
void bitboard(U64 board);
