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
    check_pos_white_bishop(white_p, black_p);
    check_pos_black_bishop(white_p, black_p);
    check_pos_white_rook(white_p, black_p);
    check_pos_black_rook(white_p, black_p);
    check_pos_white_queen(white_p, black_p);
    check_pos_black_queen(white_p, black_p);
    check_pos_pawn(white_p, black_p);
    check_pos_knight(white_p, black_p);
    check_pos_king(white_p, black_p);
}

U64* define_white_piece(Piece &white_p, int cur_square){
    if(white_p.Bishop & (1ULL << cur_square)){
        return &white_p.Bishop;
    }else if(white_p.King & (1ULL << cur_square)){
        return &white_p.King;
    }else if(white_p.Knight & (1ULL << cur_square)){
        return &white_p.Knight;
    }else if(white_p.Pawn & (1ULL << cur_square)){
        return &white_p.Pawn;
    }else if(white_p.Queen & (1ULL << cur_square)){
        return &white_p.Queen;
    }else if(white_p.Rook & (1ULL << cur_square)){
        return &white_p.Rook;
    }
    return nullptr;
}

U64* define_black_piece(Piece &black_p, int cur_square){
    if(black_p.Bishop & (1ULL << cur_square)){
        return &black_p.Bishop;
    }else if(black_p.King & (1ULL << cur_square)){
        return &black_p.King;
    }else if(black_p.Knight & (1ULL << cur_square)){
        return &black_p.Knight;
    }else if(black_p.Pawn & (1ULL << cur_square)){
        return &black_p.Pawn;
    }else if(black_p.Queen & (1ULL << cur_square)){
        return &black_p.Queen;
    }else if(black_p.Rook & (1ULL << cur_square)){
        return &black_p.Rook;
    }
    return nullptr;
}

std::vector <U64> define_piece_PMW(Piece &white_p, U64 defined_piece){
    if(defined_piece == white_p.Bishop) return possible_moves_bishop_white;
    if(defined_piece == white_p.King) return possible_moves_king_white;
    if(defined_piece == white_p.Knight) return possible_moves_knight_white;
    if(defined_piece == white_p.Pawn) return possible_moves_pawn_white;
    if(defined_piece == white_p.Queen) return possible_moves_queen_white;
    if(defined_piece == white_p.Rook) return possible_moves_rook_white;
    return {0};
}

std::vector <U64> define_piece_PMB(Piece &black_p, U64 defined_piece){
    if(defined_piece == black_p.Bishop) return possible_moves_bishop_black;
    if(defined_piece == black_p.King) return possible_moves_king_black;
    if(defined_piece == black_p.Knight) return possible_moves_knight_black;
    if(defined_piece == black_p.Pawn) return possible_moves_pawn_black;
    if(defined_piece == black_p.Queen) return possible_moves_queen_black;
    if(defined_piece == black_p.Rook) return possible_moves_rook_black;
    return {0};
}

// defined_piece_Possible_Moves_White/Black PMW/PMB

bool make_move_white(Piece &white_p, Piece &black_p, int cur_square, int next_square, U64 in_check){
    U64* defined_white_piece = define_white_piece(white_p, cur_square);
    if(!defined_white_piece) return 0;
    std::vector <U64> defined_piece_PMW = define_piece_PMW(white_p, *defined_white_piece);
    if(in_check){
        defined_piece_PMW[cur_square] &= in_check;
    }
    if(defined_piece_PMW[cur_square] & (1ULL << next_square)){
        if(*defined_white_piece == white_p.Pawn){
            count_moves_pawn_white[(1ULL << next_square)] = count_moves_pawn_white[(1ULL << cur_square)] + 1;
            count_moves_pawn_white.erase((1ULL << cur_square));
        }
        white_p.del_bit(cur_square, *defined_white_piece);
        white_p.add_bit(next_square, *defined_white_piece);
        U64* defined_black_piece = define_black_piece(black_p, next_square);
        if(defined_black_piece){
            black_p.del_bit(next_square, *defined_black_piece);
        }
        update_all_occupancy(white_p, black_p);
        update_moves_pieces(white_p, black_p);
        return 1;
    }
    return 0;
}

// defined_piece_Possible_Moves_White/Black PMW/PMB

bool make_move_black(Piece &white_p, Piece &black_p, int cur_square, int next_square, U64 in_check){
    U64* defined_black_piece = define_black_piece(black_p, cur_square);
    if(!defined_black_piece) return 0;
    std::vector <U64> defined_piece_PMB = define_piece_PMB(black_p, *defined_black_piece);
    if(in_check){
        defined_piece_PMB[cur_square] &= in_check;
    }
    if(defined_piece_PMB[cur_square] & (1ULL << next_square)){
        if(*defined_black_piece == black_p.Pawn){
            count_moves_pawn_black[(1ULL << next_square)] = count_moves_pawn_black[(1ULL << cur_square)] + 1;
            count_moves_pawn_black.erase((1ULL << cur_square));
        }
        black_p.del_bit(cur_square, *defined_black_piece);
        black_p.add_bit(next_square, *defined_black_piece);
        U64 *defined_white_piece = define_white_piece(white_p, next_square);
        if(defined_white_piece){
            white_p.del_bit(next_square, *defined_white_piece);
        }
        update_all_occupancy(white_p, black_p);
        update_moves_pieces(white_p, black_p);
        return 1;
    }
    return 0;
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