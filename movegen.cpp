#include <iostream>
#include "movegen.hpp"

U64 delete_pos_bishop(int square_pos, U64 actual_moves_bishop){
    int j = square_pos - 9, last = square_pos % 8;
    bool flag = false;
    while(j >= 0 && last > j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j -= 9; 
    }
    j = square_pos - 7, last = 0;
    flag = false;
    while(j >= 0 && last < j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j -= 7;
    }
    j = square_pos + 9, last = 0;
    flag = false;
    while(j < 64 && last < j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j += 9; 
    }
    j = square_pos + 7, last = square_pos % 8;
    flag = false;
    while(j < 64 && last > j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))) flag = true;
        last = j % 8;
        j += 7;
    }
    std::cout << "actual_moves_bishop" << std::endl;
    bitboard(actual_moves_bishop);
    std::cout << "-------------------" << std::endl;
    return actual_moves_bishop;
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
        // actual_bishop_moves |= (bitboards[1] & bishop_attack[position_bishops[i]]);
        // bitboard(actual_bishop_moves);        
    }
    return 0;
}