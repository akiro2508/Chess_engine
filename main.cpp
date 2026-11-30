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
    white_p.del_bit(61ULL, white_p.Bishop);
    white_p.add_bit(44ULL, white_p.Bishop);
    white_p.add_bit(51ULL, white_p.Bishop);
    update_all_occupancy(white_p, black_p);
    check_pos_white_bishop(white_p);
    return 0;
}