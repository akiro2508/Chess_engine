#include "types.hpp"
#include "attacks.hpp"

U64 king_attack[64];
U64 queen_attack[64];
U64 bishop_attack[64];
U64 knight_attack[64];
U64 rook_attack[64];
U64 pawn_attack[2][64];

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
        while(j >= 0 && j / 8 == i / 8){
            rook_attack[i] |= (1ULL << j);
            j--;
        }
        j = i + 1;
        while(j >= 0 && j / 8 == i / 8){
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