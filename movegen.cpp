#include <iostream>
#include "movegen.hpp"
#include "attacks.hpp"

std::vector <U64> possible_moves_bishop_white(64);
std::vector <U64> possible_moves_bishop_black(64);
std::vector <U64> possible_moves_rook_white(64);
std::vector <U64> possible_moves_rook_black(64);
std::vector <U64> possible_moves_queen_white(64);
std::vector <U64> possible_moves_queen_black(64);
std::vector <U64> possible_moves_pawn_white(64);
std::vector <U64> possible_moves_pawn_black(64);
std::vector <U64> possible_moves_knight_white(64);
std::vector <U64> possible_moves_knight_black(64);
std::vector <U64> possible_moves_king_white(64);
std::vector <U64> possible_moves_king_black(64);

std::map <U64, int> count_moves_pawn_white;
std::map <U64, int> count_moves_pawn_black;

void init_cnt_moves_pawn(Piece &white_p, Piece &black_p){
    U64 last = white_p.Pawn;
    int cnt = __builtin_ctzll(white_p.Pawn);
    while(last){
        U64 pos_square = (1ULL << cnt);
        count_moves_pawn_white[pos_square] = 0;
        last &= last - 1;
        cnt = __builtin_ctzll(last);
    }
    last = black_p.Pawn;
    cnt = __builtin_ctzll(black_p.Pawn);
    while(last){
        int pos_square = (1ULL << cnt);
        count_moves_pawn_black[pos_square] = 0;
        last &= last - 1;
        cnt = __builtin_ctzll(last);
    }
}

U64 delete_pos_bishop(int square_pos, U64 actual_moves_bishop, int color){
    int j = square_pos - 9, last = square_pos % 8;
    bool flag = false;
    while(j >= 0 && last > j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_bishop |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j -= 9; 
    }
    j = square_pos - 7, last = 0;
    flag = false;
    while(j >= 0 && last < j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_bishop |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j -= 7;
    }
    j = square_pos + 9, last = 0;
    flag = false;
    while(j < 64 && last < j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_bishop |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j += 9; 
    }
    j = square_pos + 7, last = square_pos % 8;
    flag = false;
    while(j < 64 && last > j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_bishop |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j += 7;
    }
    return actual_moves_bishop;
}

void check_pos_white_bishop(Piece &white_p){
    int position_bishops[64];
    for(int i = 0; i < 64; i++){
        position_bishops[i] = 0;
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
        U64 actual_moves_bishop = bishop_attack[position_bishops[i]];
        actual_moves_bishop &= ~bitboards[2];
        actual_moves_bishop = delete_pos_bishop(position_bishops[i], actual_moves_bishop, 1);
        possible_moves_bishop_white[position_bishops[i]] = actual_moves_bishop;    
    }
}

void check_pos_black_bishop(Piece &black_p){
    int position_bishops[64];
    for(int i = 0; i < 64; i++){
        position_bishops[i] = 0;
    }
    int count_bishops = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(black_p.Bishop & square_pos){
            position_bishops[count_bishops] = i;
            count_bishops++;
        }
    }
    for(int i = 0; i < count_bishops; i++){
        U64 actual_moves_bishop = bishop_attack[position_bishops[i]];
        actual_moves_bishop &= ~bitboards[2];
        actual_moves_bishop = delete_pos_bishop(position_bishops[i], actual_moves_bishop, 0);  
        possible_moves_bishop_black[position_bishops[i]] = actual_moves_bishop;    
    }
}

U64 delete_pos_rook(int square_pos, U64 actual_moves_rook, int color){
    int j = square_pos - 8;
    bool flag = false;
    while(j >= 0){
        if(flag && (actual_moves_rook & (1ULL << j))) actual_moves_rook ^= (1ULL << j);   
        if(!(actual_moves_rook & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_rook |= (1ULL << j);
            }
            flag = true;
        }
        j -= 8;
    }
    j = square_pos + 8;
    flag = false;
    while(j < 64){
        if(flag && (actual_moves_rook & (1ULL << j))) actual_moves_rook ^= (1ULL << j);   
        if(!(actual_moves_rook & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_rook |= (1ULL << j);
            }
            flag = true;
        }
        j += 8;
    }
    j = square_pos - 1;
    flag = false;
    while(j >= 0 && j / 8 == square_pos / 8){
        if(flag && (actual_moves_rook & (1ULL << j))) actual_moves_rook ^= (1ULL << j);   
        if(!(actual_moves_rook & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_rook |= (1ULL << j);
            }
            flag = true;
        }
        j--;
    }
    j = square_pos + 1;
    flag = false;
    while(j >= 0 && j / 8 == square_pos / 8){
        if(flag && (actual_moves_rook & (1ULL << j))) actual_moves_rook ^= (1ULL << j);   
        if(!(actual_moves_rook & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_rook |= (1ULL << j);
            }
            flag = true;
        }
        j++;
    }
    return actual_moves_rook;
}

void check_pos_white_rook(Piece &white_p){
    int position_rooks[64];
    for(int i = 0; i < 64; i++){
        position_rooks[i] = 0;
    }
    int count_rooks = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(white_p.Rook & square_pos){
            position_rooks[count_rooks] = i;
            count_rooks++;
        }
    }
    for(int i = 0; i < count_rooks; i++){
        U64 actual_moves_rook = rook_attack[position_rooks[i]];
        actual_moves_rook &= ~bitboards[2];
        actual_moves_rook = delete_pos_rook(position_rooks[i], actual_moves_rook, 1);
        possible_moves_rook_white[position_rooks[i]] = actual_moves_rook;    
    }
}

void check_pos_black_rook(Piece &black_p){
    int position_rooks[64];
    for(int i = 0; i < 64; i++){
        position_rooks[i] = 0;
    }
    int count_rooks = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(black_p.Rook & square_pos){
            position_rooks[count_rooks] = i;
            count_rooks++;
        }
    }
    for(int i = 0; i < count_rooks; i++){
        U64 actual_moves_rook = rook_attack[position_rooks[i]];
        actual_moves_rook &= ~bitboards[2];
        actual_moves_rook = delete_pos_rook(position_rooks[i], actual_moves_rook, 0);
        possible_moves_rook_black[position_rooks[i]] = actual_moves_rook;    
    }
}

U64 delete_pos_queen(int square_pos, U64 actual_moves_queen, int color){
    // gorizontal and vertical
    int j = square_pos - 8;
    bool flag = false;
    while(j >= 0){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        j -= 8;
    }
    j = square_pos + 8;
    flag = false;
    while(j < 64){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        j += 8;
    }
    j = square_pos - 1;
    flag = false;
    while(j >= 0 && j / 8 == square_pos / 8){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        j--;
    }
    j = square_pos + 1;
    flag = false;
    while(j >= 0 && j / 8 == square_pos / 8){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        j++;
    }
    // diagonal
    int last = square_pos % 8;
    j = square_pos - 9;
    flag = false;
    while(j >= 0 && last > j % 8){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j -= 9; 
    }
    j = square_pos - 7, last = 0;
    flag = false;
    while(j >= 0 && last < j % 8){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j -= 7;
    }
    j = square_pos + 9, last = 0;
    flag = false;
    while(j < 64 && last < j % 8){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j += 9; 
    }
    j = square_pos + 7, last = square_pos % 8;
    flag = false;
    while(j < 64 && last > j % 8){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_queen |= (1ULL << j);
            }
            flag = true;
        }
        last = j % 8;
        j += 7;
    }
    return actual_moves_queen;
}

void check_pos_white_queen(Piece &white_p){
    int position_queens[64];
    for(int i = 0; i < 64; i++){
        position_queens[i] = 0;
    }
    int count_queens = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(white_p.Queen & square_pos){
            position_queens[count_queens] = i;
            count_queens++;
        }
    }
    for(int i = 0; i < count_queens; i++){
        U64 actual_moves_queen = queen_attack[position_queens[i]];
        actual_moves_queen &= ~bitboards[2];
        actual_moves_queen = delete_pos_queen(position_queens[i], actual_moves_queen, 1);
        possible_moves_queen_white[position_queens[i]] = actual_moves_queen;    
    }
}

void check_pos_black_queen(Piece &black_p){
    int position_queens[64];
    for(int i = 0; i < 64; i++){
        position_queens[i] = 0;
    }
    int count_queens = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(black_p.Queen & square_pos){
            position_queens[count_queens] = i;
            count_queens++;
        }
    }
    for(int i = 0; i < count_queens; i++){
        U64 actual_moves_queen = queen_attack[position_queens[i]];
        actual_moves_queen &= ~bitboards[2];
        actual_moves_queen = delete_pos_queen(position_queens[i], actual_moves_queen, 0);
        possible_moves_queen_black[position_queens[i]] = actual_moves_queen;    
    }
}

void check_pos_pawn(Piece &white_p, Piece &black_p){
    // WHITE PAWNS
    int position_pawns[64];
    for(int i = 0; i < 64; i++){
        position_pawns[i] = 0;
    }
    int count_pawns = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(white_p.Pawn & square_pos){
            position_pawns[count_pawns] = i;
            count_pawns++;
        }
    }
    for(int i = 0; i < count_pawns; i++){
        U64 actual_moves_pawn = pawn_attack[0][position_pawns[i]];
        actual_moves_pawn &= ~bitboards[0];
        possible_moves_pawn_white[position_pawns[i]] = actual_moves_pawn;    
    }
    U64 last = white_p.Pawn;
    int cnt = __builtin_ctzll(white_p.Pawn);
    while(last){
        U64 pos_square = (1ULL << cnt);
        if(count_moves_pawn_white[pos_square] == 0){
            U64 next_pos_square = (1ULL << (cnt - 8));
            if(!(next_pos_square & bitboards[2])){
                possible_moves_pawn_white[cnt] |= next_pos_square;
                next_pos_square = (1ULL << (cnt - 16));
                if(!(next_pos_square & bitboards[2])){
                    possible_moves_pawn_white[cnt] |= next_pos_square;
                }
            }   
        }
        last &= last - 1;
        cnt = __builtin_ctzll(last);
    }
    // BLACK PAWNS
    for(int i = 0; i < 64; i++){
        position_pawns[i] = 0;
    }
    count_pawns = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(black_p.Pawn & square_pos){
            position_pawns[count_pawns] = i;
            count_pawns++;
        }
    }
    for(int i = 0; i < count_pawns; i++){
        U64 actual_moves_pawn = pawn_attack[1][position_pawns[i]];
        actual_moves_pawn &= ~bitboards[1];
        possible_moves_pawn_black[position_pawns[i]] = actual_moves_pawn;    
    }
    last = black_p.Pawn;
    cnt = __builtin_ctzll(black_p.Pawn);
    while(last){
        U64 pos_square = (1ULL << cnt);
        if(count_moves_pawn_black[pos_square] == 0){
            U64 next_pos_square = (1ULL << (cnt + 8));
            if(!(next_pos_square & bitboards[2])){
                possible_moves_pawn_black[cnt] |= next_pos_square;
                next_pos_square = (1ULL << (cnt + 16));
                if(!(next_pos_square & bitboards[2])){
                    possible_moves_pawn_black[cnt] |= next_pos_square;
                }
            }   
        }
        last &= last - 1;
        cnt = __builtin_ctzll(last);
    }
}

void check_pos_knight(Piece &white_p, Piece &black_p){
    // white knights
    int position_knights[64];
    for(int i = 0; i < 64; i++){
        position_knights[i] = 0;
    }
    int count_knights = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(white_p.Knight & square_pos){
            position_knights[count_knights] = i;
            count_knights++;
        }
    }
    for(int i = 0; i < count_knights; i++){
        U64 actual_moves_knight = knight_attack[position_knights[i]];
        actual_moves_knight &= ~bitboards[0];
        possible_moves_knight_white[position_knights[i]] = actual_moves_knight;    
    }
    // black knights
    for(int i = 0; i < 64; i++){
        position_knights[i] = 0;
    }
    count_knights = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(black_p.Knight & square_pos){
            position_knights[count_knights] = i;
            count_knights++;
        }
    }
    for(int i = 0; i < count_knights; i++){
        U64 actual_moves_knight = knight_attack[position_knights[i]];
        actual_moves_knight &= ~bitboards[1];
        possible_moves_knight_black[position_knights[i]] = actual_moves_knight;    
    }
}

void check_pos_king(Piece &white_p, Piece &black_p){
    // white king
    int position_king = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(white_p.King & square_pos){
            position_king = i;
            break;
        }
    }
    U64 actual_moves_king = king_attack[position_king];
    actual_moves_king &= ~bitboards[0];
    possible_moves_king_white[position_king] = actual_moves_king;    
    // black kings
    position_king = 0;
    for(int i = 0; i < 64; i++){
        U64 square_pos = (1ULL << i);
        if(black_p.King & square_pos){
            position_king = i;
            break;
        }
    }
    actual_moves_king = king_attack[position_king];
    actual_moves_king &= ~bitboards[1];
    possible_moves_king_black[position_king] = actual_moves_king;  
}




