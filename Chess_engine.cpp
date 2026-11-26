#include <iostream>
#include <vector>
#include <string>
#include <math.h>
#define U64 unsigned long long

U64 king_attack[64];
U64 queen_attack[64];
U64 bishop_attack[64];
U64 knight_attack[64];
U64 rook_attack[64];
U64 pawn_attack[2][64];

U64 bitboards[3];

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
/*
  a b c d e f g h
8 0 0 0 0 0 0 0 0 
7 0 0 0 0 0 0 0 0 
6 0 0 0 0 0 0 0 0 
5 0 0 0 0 0 0 0 0 
4 0 0 0 0 0 0 0 0 
3 0 0 0 0 0 0 0 0 
2 0 0 0 0 0 0 0 0 
1 0 0 0 0 0 0 0 0
*/
void attack_pos_king(){
    for(int i = 0; i < 64; i++){
        U64 square_pos_p = (1ULL << i);
        if(square_pos_p >> 1ULL && i % 8 != 0) king_attack[i] |= (square_pos_p >> 1ULL);
        if(square_pos_p >> 9ULL && i % 8 != 0) king_attack[i] |= (square_pos_p >> 9ULL);
        king_attack[i] |= (square_pos_p >> 8ULL);
        if(square_pos_p >> 7ULL && (i + 1) % 8 != 0) king_attack[i] |= (square_pos_p >> 7ULL);
        if((i + 1) % 8 != 0) king_attack[i] |= (square_pos_p << 1ULL);
        if((i + 1) % 8 != 0) king_attack[i] |= (square_pos_p << 9ULL);
        if(i < 56) king_attack[i] |= (square_pos_p << 8ULL);
        if(i % 8 != 0) king_attack[i] |= (square_pos_p << 7ULL); 
    }
}

void attack_pos_pawn(){
    for(int i = 0; i < 56; i++){
        U64 square_pos_p = (1ULL << i);
        if(square_pos_p >> 9ULL && i % 8 != 0) pawn_attack[0][i] |= (square_pos_p >> 9ULL);
        // pawn_attack[0][i] |= (square_pos_p >> 8ULL);
        if(square_pos_p >> 7ULL && (i + 1) % 8 != 0) pawn_attack[0][i] |= (square_pos_p >> 7ULL);
        // if(i >= 48 && i <= 55) pawn_attack[0][i] |= (square_pos_p >> 16ULL);
    }
    for(int i = 8; i < 64; i++){
        U64 square_pos_p = (1ULL << i);
        // if((i + 1) % 8 != 0) pawn_attack[1][i] |= (square_pos_p << 1ULL);
        if((i + 1) % 8 != 0) pawn_attack[1][i] |= (square_pos_p << 9ULL);
        // if(i < 56) pawn_attack[1][i] |= (square_pos_p << 8ULL);
        if(i % 8 != 0) pawn_attack[1][i] |= (square_pos_p << 7ULL); 
    }
}

void attack_pos_knight(){
    for(int i = 0; i < 64; i++){
        U64 square_pos_p = (1ULL << i);
        int col = i / 8;
        if((i - 17) / 8 + 2 == col) knight_attack[i] |= (square_pos_p >> 17ULL);
        if((i - 10) / 8 + 1 == col) knight_attack[i] |= (square_pos_p >> 10ULL);
        if((i - 6) / 8 + 1 == col) knight_attack[i] |= (square_pos_p >> 6ULL);
        if((i - 15) / 8 + 2 == col) knight_attack[i] |= (square_pos_p >> 15ULL);
        if((i + 10) / 8 - 1 == col) knight_attack[i] |= (square_pos_p << 10ULL);
        if((i + 17) / 8 - 2 == col) knight_attack[i] |= (square_pos_p << 17ULL);
        if((i + 6) / 8 - 1 == col) knight_attack[i] |= (square_pos_p << 6ULL);
        if((i + 15) / 8 - 2 == col) knight_attack[i] |= (square_pos_p << 15ULL);
    }
}

void attack_pos_bishop(){
    for(int i = 0; i < 64; i++){
        int j = i - 9, last = i % 8;
        while(j >= 0 && last > j % 8){
            bishop_attack[i] |= (1ULL << j);
            last = j % 8;
            j -= 9; 
        }
        j = i - 7, last = 0;
        while(j >= 0 && last < j % 8){
            bishop_attack[i] |= (1ULL << j);
            last = j % 8;
            j -= 7;
        }
        j = i + 9, last = 0;
        while(j < 64 && last < j % 8){
            bishop_attack[i] |= (1ULL << j);
            last = j % 8;
            j += 9; 
        }
        j = i + 7, last = i % 8;
        while(j < 64 && last > j % 8){
            bishop_attack[i] |= (1ULL << j);
            last = j % 8;
            j += 7;
        }
    }
}

U64 delete_pos_bishop(int square_pos, U64 actual_moves_bishop){
    int j = square_pos - 9, last = square_pos % 8;
    bool flag = false;
    while(j >= 0 && last > j % 8){
        if(flag) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j -= 9; 
    }
    j = square_pos - 7, last = 0;
    flag = false;
    while(j >= 0 && last < j % 8){
        if(flag) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j -= 7;
    }
    j = square_pos + 9, last = 0;
    flag = false;
    while(j < 64 && last < j % 8){
        if(flag) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j += 9; 
    }
    j = square_pos + 7, last = square_pos % 8;
    flag = false;
    while(j < 64 && last > j % 8){
        if(flag) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j += 7;
    }
    std::cout << "actual_moves_bishop" << std::endl;
    bitboard(actual_moves_bishop);
    std::cout << "-------------------" << std::endl;
    return actual_moves_bishop;
}

void attack_pos_rook(){
    for(int i = 0; i < 64; i++){
        int j = i - 8;
        while(j >= 0){
            rook_attack[i] |= (1ULL << j);
            j -= 8;
        }
        j = i + 8;
        while(j < 64){
            rook_attack[i] |= (1ULL << j);
            j += 8;
        }
        j = i - 1;
        while(j / 8 == i / 8){
            rook_attack[i] |= (1ULL << j);
            j--;
        }
        j = i + 1;
        while(j / 8 == i / 8){
            rook_attack[i] |= (1ULL << j);
            j++;
        }
    }
}

void attack_pos_queen(){
    for(int i = 0; i < 64; i++){
        queen_attack[i] = bishop_attack[i] | rook_attack[i];
    }
}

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

U64 check_pos_white_bishop(Piece &white_p){
    U64 position_bishops[64];
    for(int i = 0; i < 64; i++){
        position_bishops[i] = 0ULL;
    }
    int count_bishops = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(white_p.Bishop & square_pos){
            position_bishops[count_bishops] = i;
            count_bishops++;
        }
    }
    for(int i = 0; i < count_bishops; i++){
        U64 actual_bishop_moves = bishop_attack[position_bishops[i]];
        actual_bishop_moves &= ~bitboards[2];
        actual_bishop_moves = delete_pos_bishop(position_bishops[i], actual_bishop_moves);
        actual_bishop_moves |= (bitboards[1] & bishop_attack[position_bishops[i]]);
        bitboard(actual_bishop_moves);        
    }
    return 0;
}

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
    check_pos_white_bishop(white_p);
    return 0;
}