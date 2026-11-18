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
        int j = i - 9, last = i % 8;
        // attacking positions on diagonal
        while(j >= 0 && last > j % 8){
            queen_attack[i] |= (1ULL << j);
            last = j % 8;
            j -= 9; 
        }
        j = i - 7, last = 0;
        while(j >= 0 && last < j % 8){
            queen_attack[i] |= (1ULL << j);
            last = j % 8;
            j -= 7;
        }
        j = i + 9, last = 0;
        while(j < 64 && last < j % 8){
            queen_attack[i] |= (1ULL << j);
            last = j % 8;
            j += 9; 
        }
        j = i + 7, last = i % 8;
        while(j < 64 && last > j % 8){
            queen_attack[i] |= (1ULL << j);
            last = j % 8;
            j += 7;
        }
        // attacking position on vertical and gorizontal
        j = i - 8;
        while(j >= 0){
            queen_attack[i] |= (1ULL << j);
            j -= 8;
        }
        j = i + 8;
        while(j < 64){
            queen_attack[i] |= (1ULL << j);
            j += 8;
        }
        j = i - 1;
        while(j / 8 == i / 8){
            queen_attack[i] |= (1ULL << j);
            j--;
        }
        j = i + 1;
        while(j / 8 == i / 8){
            queen_attack[i] |= (1ULL << j);
            j++;
        }
        bitboard(queen_attack[i]);
    }
}

int main(){
    Piece white_p, black_p;
    white_p.add_bit(1, white_p.King);
    // white_p.add_bit(18, white_p.Knight);
    // bitboard(white_p.Knight);
    std::cout << "bitboard with attacks" << std::endl;
    attack_pos_queen();
    return 0;
}