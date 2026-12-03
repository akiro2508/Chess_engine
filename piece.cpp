#include <iostream>
#include "types.hpp"
#include "piece.hpp"
#include "movegen.hpp"

U64 bitboards[3];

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

void update_all_occupancy(Piece &white_p, Piece &black_p){
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
}

void update_moves_pieces(Piece &white_p, Piece &black_p){
    check_pos_white_bishop(white_p);
    check_pos_black_bishop(black_p);
    check_pos_white_rook(white_p);
    check_pos_black_rook(black_p);
    check_pos_white_queen(white_p);
    check_pos_black_queen(black_p);
    check_pos_pawn(white_p, black_p);
    check_pos_knight(white_p, black_p);
    check_pos_king(white_p, black_p);
}

void bitboard(U64 board){
    std::cout << "  a b c d e f g h" << std:: endl;
    for(int i = 0; i < 8; i++){
        std::cout << 8 - i << " ";
        for(int j = 0; j < 8; j++){
            int square = (i * 8) + j;
            std::cout << ((board & (1ULL << square)) ? 1 : 0) << " ";
        }
        std::cout << std::endl;
    }
}