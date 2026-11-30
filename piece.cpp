#include "types.hpp"
#include "piece.hpp"

void board_start_positions(Piece &white_p, Piece &black_p){
    black_p.Pawn   = 0x000000000000FF00ULL; 
    black_p.Knight = 0x0000000000000042ULL; 
    black_p.Bishop = 0x0000000000000024ULL; 
    black_p.Rook   = 0x0000000000000081ULL; 
    black_p.Queen  = 0x0000000000000008ULL; 
    black_p.King   = 0x0000000000000010ULL;
    white_p.Pawn   = 0x00FF000000000000ULL; 
    white_p.Knight = 0x4200000000000000ULL; 
    white_p.Bishop = 0x2400000000000000ULL; 
    white_p.Rook   = 0x8100000000000000ULL; 
    white_p.Queen  = 0x0800000000000000ULL; 
    white_p.King   = 0x1000000000000000ULL;
}

U64 get_white_occupancy(Piece &white_p){
    return white_p.Pawn | white_p.Knight | white_p.Bishop | white_p.Rook | white_p.Queen | white_p.King;
}

U64 get_black_occupancy(Piece &black_p){
    return black_p.Pawn | black_p.Knight | black_p.Bishop | black_p.Rook | black_p.Queen | black_p.King;
}

U64 get_both_occupancy(Piece &white_p, Piece &black_p){
    return get_black_occupancy(black_p) | get_white_occupancy(white_p);
}