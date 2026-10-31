#include <iostream>
#include <vector>
#include <string>
#include <math.h>
#define U64 unsigned long long

class Piece{
public:
    U64 King = 0;
    U64 Queen = 0;
    U64 Rook = 0;
    U64 Bishop = 0;
    U64 Knight = 0;
    U64 Pawn = 0;
    bool get_bit(U64 square, U64 select_p){
       return (select_p & (1 << square)); 
    }
    void add_bit(U64 square, U64 select_p){
        select_p = (1 << square);
    }
    void del_bit(U64 square, U64 select_p){
        (get_bit(square, select_p)) ? select_p ^= (1 << square) : 0ULL;
    }
};

void bitboard(U64 board){
    std::cout << "  a b c d e f g h" << std:: endl;
    for(int i = 0; i < 8; i++){
        std::cout << i + 1 << " ";
        for(int j = 0; j < 8; j++){
            int square = (i * 8) + j;
            std::cout << (board & (1 << square)) << " ";
        }
        std::cout << std::endl;
    }
    
}

int main(){
    Piece white_p, black_p;

    bitboard(white_p.Queen);
    return 0;
}