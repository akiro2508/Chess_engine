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

U64 define_color_King(Piece &white_p, Piece &black_p, int color){
    if(color == 1){
        return white_p.King;
    }
    return black_p.King;
}

U64 delete_pos_bishop(Piece &white_p, Piece &black_p, int square_pos, U64 actual_moves_bishop, bool color, bool through_king){
    U64 color_King = define_color_King(white_p, black_p, color);
    int j = square_pos - 9, last = square_pos % 8;
    bool flag = false;
    while(j >= 0 && last > j % 8){
        if(flag && (actual_moves_bishop & (1ULL << j))) actual_moves_bishop ^= (1ULL << j);   
        if(!(actual_moves_bishop & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
            if((!flag && bitboards[color] & (1ULL << j))){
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
        if(!(actual_moves_bishop & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){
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
        if(!(actual_moves_bishop & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_bishop & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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

void check_pos_white_bishop(Piece &white_p, Piece &black_p){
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
        actual_moves_bishop = delete_pos_bishop(white_p, black_p, position_bishops[i], actual_moves_bishop, 1, 0);
        possible_moves_bishop_white[position_bishops[i]] = actual_moves_bishop;    
    }
}

void check_pos_black_bishop(Piece &white_p, Piece &black_p){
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
        actual_moves_bishop = delete_pos_bishop(white_p, black_p, position_bishops[i], actual_moves_bishop, 0, 0);  
        possible_moves_bishop_black[position_bishops[i]] = actual_moves_bishop;    
    }
}

U64 delete_pos_rook(Piece &white_p, Piece &black_p, int square_pos, U64 actual_moves_rook, bool color, bool through_king){
    U64 color_King = define_color_King(white_p, black_p, color);
    int j = square_pos - 8;
    bool flag = false;
    while(j >= 0){
        if(flag && (actual_moves_rook & (1ULL << j))) actual_moves_rook ^= (1ULL << j);   
        if(!(actual_moves_rook & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_rook & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_rook & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){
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
        if(!(actual_moves_rook & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
            if(!flag && bitboards[color] & (1ULL << j)){
                actual_moves_rook |= (1ULL << j);
            }
            flag = true;
        }
        j++;
    }
    return actual_moves_rook;
}

void check_pos_white_rook(Piece &white_p, Piece &black_p){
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
        actual_moves_rook = delete_pos_rook(white_p, black_p, position_rooks[i], actual_moves_rook, 1, 0);
        possible_moves_rook_white[position_rooks[i]] = actual_moves_rook;    
    }
}

void check_pos_black_rook(Piece &white_p, Piece &black_p){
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
        actual_moves_rook = delete_pos_rook(white_p, black_p, position_rooks[i], actual_moves_rook, 0, 0);
        possible_moves_rook_black[position_rooks[i]] = actual_moves_rook;    
    }
}

U64 delete_pos_queen(Piece &white_p, Piece &black_p, int square_pos, U64 actual_moves_queen, bool color, bool through_king){
    // gorizontal and vertical
    U64 color_King = define_color_King(white_p, black_p, color);
    int j = square_pos - 8;
    bool flag = false;
    while(j >= 0){
        if(flag && (actual_moves_queen & (1ULL << j))) actual_moves_queen ^= (1ULL << j);   
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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
        if(!(actual_moves_queen & (1ULL << j)) && 
            ((through_king && !(color_King & (1ULL << j))) || (!through_king))){ 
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

void check_pos_white_queen(Piece &white_p, Piece &black_p){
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
        actual_moves_queen = delete_pos_queen(white_p, black_p, position_queens[i], actual_moves_queen, 1, 0);
        possible_moves_queen_white[position_queens[i]] = actual_moves_queen;    
    }
}

void check_pos_black_queen(Piece &white_p, Piece &black_p){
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
        actual_moves_queen = delete_pos_queen(white_p, black_p, position_queens[i], actual_moves_queen, 0, 0);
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
        actual_moves_pawn &= bitboards[1];
        possible_moves_pawn_white[position_pawns[i]] = actual_moves_pawn;    
    }
    U64 last = white_p.Pawn;
    int cnt = __builtin_ctzll(white_p.Pawn);
    while(last){
        U64 pos_square = (1ULL << cnt);
        U64 next_pos_square = (1ULL << (cnt - 8));
        if(!(next_pos_square & bitboards[2])){
            possible_moves_pawn_white[cnt] |= next_pos_square;
            next_pos_square = (1ULL << (cnt - 16));
            if(!(next_pos_square & bitboards[2]) && count_moves_pawn_white[pos_square] == 0){
                possible_moves_pawn_white[cnt] |= next_pos_square;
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
        actual_moves_pawn &= bitboards[0];
        possible_moves_pawn_black[position_pawns[i]] = actual_moves_pawn;    
    }
    last = black_p.Pawn;
    cnt = __builtin_ctzll(black_p.Pawn);
    while(last){
        U64 pos_square = (1ULL << cnt);
        U64 next_pos_square = (1ULL << (cnt + 8));
        if(!(next_pos_square & bitboards[2])){
            possible_moves_pawn_black[cnt] |= next_pos_square;
            next_pos_square = (1ULL << (cnt + 16));
            if(!(next_pos_square & bitboards[2]) && count_moves_pawn_black[pos_square] == 0){
                possible_moves_pawn_black[cnt] |= next_pos_square;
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

U64 block_move_king_white(Piece &white_p, Piece &black_p, U64 actual_moves_king){
    U64 last = black_p.Bishop;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~delete_pos_bishop(white_p, black_p, pos_square, bishop_attack[pos_square], 1, 1);
        last &= last - 1;
    }
    last = black_p.Rook;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~delete_pos_rook(white_p, black_p, pos_square, rook_attack[pos_square], 1, 1);
        last &= last - 1;
    }
    last = black_p.Queen;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~delete_pos_queen(white_p, black_p, pos_square, queen_attack[pos_square], 1, 1);
        last &= last - 1;
    }
    last = black_p.Knight;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~knight_attack[pos_square];
        last &= last - 1;
    }
    last = black_p.King;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~king_attack[pos_square];
        last &= last - 1;
    }
    last = black_p.Pawn;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~pawn_attack[1][pos_square];
        last &= last - 1;
    }
    return actual_moves_king;
}

U64 block_move_king_black(Piece &white_p, Piece &black_p, U64 actual_moves_king){
    U64 last = white_p.Bishop;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~delete_pos_bishop(white_p, black_p, pos_square, bishop_attack[pos_square], 0, 1);
        last &= last - 1;
    }
    last = white_p.Rook;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~delete_pos_rook(white_p, black_p, pos_square, rook_attack[pos_square], 0, 1);
        last &= last - 1;
    }
    last = white_p.Queen;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~delete_pos_queen(white_p, black_p, pos_square, queen_attack[pos_square], 0, 1);
        last &= last - 1;
    }
    last = white_p.Knight;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~knight_attack[pos_square];
        last &= last - 1;
    }
    last = white_p.King;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~king_attack[pos_square];
        last &= last - 1;
    }
    last = white_p.Pawn;
    while(last){
        int pos_square = __builtin_ctzll(last);
        actual_moves_king &= ~pawn_attack[0][pos_square];
        last &= last - 1;
    }
    return actual_moves_king;
}

void check_pos_king(Piece &white_p, Piece &black_p){
    // white king
    int position_king = __builtin_ctzll(white_p.King);
    U64 actual_moves_king = king_attack[position_king];
    actual_moves_king &= ~bitboards[0];
    actual_moves_king = block_move_king_white(white_p, black_p, actual_moves_king);
    possible_moves_king_white[position_king] = actual_moves_king;    
    // black kings
    position_king = __builtin_ctzll(black_p.King);
    actual_moves_king = king_attack[position_king];                                          
    actual_moves_king &= ~bitboards[1];
    actual_moves_king = block_move_king_black(white_p, black_p, actual_moves_king);
    possible_moves_king_black[position_king] = actual_moves_king;  
}

U64 ray_check_bishop(Piece &white_p, Piece &black_p, int cur_square, bool color){
    U64 bishop;
    std::vector <U64> possible_moves_bishop;
    if(!color){ 
        bishop = white_p.Bishop;
        possible_moves_bishop = possible_moves_bishop_white;
    }else{ 
        bishop = black_p.Bishop;
        possible_moves_bishop = possible_moves_bishop_black;
    } 
    U64 pos_bishop = __builtin_ctzll(bishop);
    int row_cur = cur_square / 8;
    int column_cur = cur_square % 8;
    for(int i = 0; i < 4; i++){
        U64 ray_attack = 0ULL;
        int row = row_cur + dx_bishop[i];
        int column = column_cur + dy_bishop[i];
        while(row >= 0 && row < 8 && column >= 0 && column < 8){
            int square = row * 8 + column;
            U64 bit_square = (1ULL << square);
            if(possible_moves_bishop[pos_bishop] & bit_square){
                 ray_attack |= bit_square;
            }
            if(bit_square & bishop){
                ray_attack |= bit_square;
                return ray_attack;    
            }
            row += dx_bishop[i];
            column += dy_bishop[i];
        }
    }
    return 0ULL;
}

U64 ray_check_rook(Piece &white_p, Piece &black_p, int cur_square, bool color){
    U64 rook;
    std::vector <U64> possible_moves_rook;
    if(!color){ 
        rook = white_p.Rook;
        possible_moves_rook = possible_moves_rook_white;
    }else{ 
        rook = black_p.Rook;
        possible_moves_rook = possible_moves_rook_black;
    } 
    U64 pos_rook = __builtin_ctzll(rook);
    int row_cur = cur_square / 8;
    int column_cur = cur_square % 8;
    for(int i = 0; i < 4; i++){
        U64 ray_attack = 0ULL;
        int row = row_cur + dx_rook[i];
        int column = column_cur + dy_rook[i];
        while(row >= 0 && row < 8 && column >= 0 && column < 8){
            int square = row * 8 + column;
            U64 bit_square = (1ULL << square);
            if(possible_moves_rook[pos_rook] & bit_square){ 
                ray_attack |= bit_square;
            }
            if(bit_square & rook){
                ray_attack |= bit_square;
                return ray_attack;    
            }
            row += dx_rook[i];
            column += dy_rook[i];
        }
    }
    return 0ULL;
}

U64 ray_check_queen(Piece &white_p, Piece &black_p, int cur_square, bool color){
    U64 queen;
    std::vector <U64> possible_moves_queen;
    if(!color){ 
        queen = white_p.Queen;
        possible_moves_queen = possible_moves_queen_white;
    }else{ 
        queen = black_p.Queen;
        possible_moves_queen = possible_moves_queen_black;
    }
    U64 pos_queen = __builtin_ctzll(queen);
    int row_cur = cur_square / 8;
    int column_cur = cur_square % 8;
    for(int i = 0; i < 8; i++){
        U64 ray_attack = 0ULL;
        int row = row_cur + dx_queen[i];
        int column = column_cur + dy_queen[i];
        while(row >= 0 && row < 8 && column >= 0 && column < 8){
            int square = row * 8 + column;
            U64 bit_square = (1ULL << square);
            if(possible_moves_queen[pos_queen] & bit_square){ 
                ray_attack |= bit_square;
            }
            if(bit_square & queen){
                ray_attack |= bit_square;
                return ray_attack;    
            }
            row += dx_queen[i];
            column += dy_queen[i];
        }
    }
    return 0ULL;
}

U64 check(Piece &white_p, Piece &black_p, int cur_square, bool color){
    U64 rays_attack = 0ULL;
    U64 ray_bishop = ray_check_bishop(white_p, black_p, cur_square, !color);
    U64 ray_rook = ray_check_rook(white_p, black_p, cur_square, !color);
    U64 ray_queen = ray_check_queen(white_p, black_p, cur_square, !color);
    if(ray_bishop) rays_attack |= ray_bishop;
    if(ray_rook) rays_attack |= ray_rook;
    if(ray_queen) rays_attack |= ray_queen;
    // There is should be implemented pinned pieces
    // bitboard(rays_attack);
    return rays_attack;
}



