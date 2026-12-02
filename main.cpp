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
    // 1. Белый слон (снимаем с f1=61, ставим на e3=44, своя преграда на d2=51)
    std::cout << "=== 1. White Bishop (e3) ===\n";
    board_start_positions(white_p, black_p);
    white_p.del_bit(61ULL, white_p.Bishop);
    white_p.add_bit(44ULL, white_p.Bishop);
    white_p.add_bit(51ULL, white_p.Bishop);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    check_pos_white_bishop(white_p);
    bitboard(possible_moves_bishop_white[44]);

    // 2. Чёрный слон (снимаем с c8=2, ставим на d4=35)
    std::cout << "=== 2. Black Bishop (d4) ===\n";
    board_start_positions(white_p, black_p);
    black_p.del_bit(2ULL, black_p.Bishop);
    black_p.add_bit(35ULL, black_p.Bishop);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    check_pos_black_bishop(black_p);
    bitboard(possible_moves_bishop_black[35]);

    // 3. Белая ладья (снимаем с a1=56, ставим на d5=27)
    std::cout << "=== 3. White Rook (d5) ===\n";
    board_start_positions(white_p, black_p);
    white_p.del_bit(56ULL, white_p.Rook);
    white_p.add_bit(27ULL, white_p.Rook);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    check_pos_white_rook(white_p);
    bitboard(possible_moves_rook_white[27]);

    // 4. Чёрная ладья (снимаем с h8=7, ставим на e4=36)
    std::cout << "=== 4. Black Rook (e4) ===\n";
    board_start_positions(white_p, black_p);
    black_p.del_bit(7ULL, black_p.Rook);
    black_p.add_bit(36ULL, black_p.Rook);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    check_pos_black_rook(black_p);
    bitboard(possible_moves_rook_black[36]);

    // 5. Белый ферзь (снимаем с d1=59, ставим на e5=28)
    std::cout << "=== 5. White Queen (e5) ===\n";
    board_start_positions(white_p, black_p);
    white_p.del_bit(59ULL, white_p.Queen);
    white_p.add_bit(28ULL, white_p.Queen);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    check_pos_white_queen(white_p);
    bitboard(possible_moves_queen_white[28]);

    // 6. Чёрный ферзь (снимаем с d8=3, ставим на d4=35)
    std::cout << "=== 6. Black Queen (d4) ===\n";
    board_start_positions(white_p, black_p);
    black_p.del_bit(3ULL, black_p.Queen);
    black_p.add_bit(35ULL, black_p.Queen);
    bitboards[0] = get_white_occupancy(white_p);
    bitboards[1] = get_black_occupancy(black_p);
    bitboards[2] = get_both_occupancy(white_p, black_p);
    check_pos_black_queen(black_p);
    bitboard(possible_moves_queen_black[35]);
    return 0;
}