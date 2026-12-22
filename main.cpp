#include <iostream>
#include "types.hpp"
#include "piece.hpp"
#include "attacks.hpp"
#include "movegen.hpp"

void starting_scheme(){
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
    init_cnt_moves_pawn(white_p, black_p);
    update_moves_pieces(white_p, black_p);
}

int main(){
    starting_scheme();
    for(int i = 8; i < 16; i++){
        bitboard(possible_moves_pawn_black[i]);
    }
    return 0;
}