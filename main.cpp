#include <iostream>
#include "types.hpp"
#include "piece.hpp"
#include "attacks.hpp"
#include "movegen.hpp"

int main(){
    Piece white_p, black_p;
    board_start_positions(white_p, black_p);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    attack_pos_king();
    attack_pos_pawn();
    attack_pos_knight();
    attack_pos_bishop();
    attack_pos_rook();
    attack_pos_queen();
    update_moves_pieces(white_p, black_p);
    add_moves_pawn();
    for(int i = 8; i < 16; i++){
        bitboard(possible_moves_pawn_black[i]);
    }
    for(int i = 48; i < 56; i++){
        bitboard(possible_moves_pawn_white[i]);
    }
    return 0;
}