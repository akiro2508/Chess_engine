#include <iostream>
#include "types.hpp"
#include "piece.hpp"
#include "attacks.hpp"
#include "movegen.hpp"

void starting_scheme(Piece &white_p, Piece &black_p){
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
    init_cnt_moves_pawn(white_p, black_p);
    update_moves_pieces(white_p, black_p);
    update_all_occupancy(white_p, black_p);
}

void display_board(Piece &white_p, Piece &black_p){
    std::cout << "  a b c d e f g h" << std:: endl;
    for(int i = 0; i < 8; i++){
        std::cout << 8 - i << " ";
        for(int j = 0; j < 8; j++){
            U64 square = (1ULL << (i * 8 + j));
            if(square & white_p.King){
                std::cout << "K";
            }
            if(square & white_p.Queen){
                std::cout << "Q";
            }
            if(square & white_p.Knight){
                std::cout << "N";
            }
            if(square & white_p.Bishop){
                std::cout << "B";
            }
            if(square & white_p.Rook){
                std::cout << "R";
            }
            if(square & white_p.Pawn){
                std::cout << "P";
            }
            if(square & black_p.King){
                std::cout << "k";
            }
            if(square & black_p.Queen){
                std::cout << "q";
            }
            if(square & black_p.Knight){
                std::cout << "n";
            }
            if(square & black_p.Bishop){
                std::cout << "b";
            }
            if(square & black_p.Rook){
                std::cout << "r";
            }
            if(square & black_p.Pawn){
                std::cout << "p";
            }
            if(!(square & bitboards[2])){
                std::cout << ".";
            }
            std::cout << " ";
        }
        std::cout << std::endl;
    }
}

int main(){
    Piece white_p, black_p;
    starting_scheme(white_p, black_p);
    display_board(white_p, black_p);
    int game = 1;
    bool turn = 0;
    while(game){
        std::cout << "Turn: ";
        int king_square;
        if(!turn){
            std::cout << "white";
            king_square = __builtin_ctzll(white_p.King);
        }else{ 
            std::cout << "black";
            king_square = __builtin_ctzll(black_p.King);
        }
        std::cout << std::endl;
        U64 in_check = check(white_p, black_p, king_square, turn);
        if(in_check){
            std::cout << "Your king is in check" << std::endl;
        }
        std::string chfrom, chto;
        std::cin >> chfrom;
        if(chfrom == "end") break;
        std::cin >> chto;
        if((int)chfrom.size() != 2 || (int)chto.size() != 2){
            std::cout<< "Illegal move. Please try again." << std::endl;
            continue;
        }
        if(!(tolower(chfrom[0]) >= 'a' && tolower(chfrom[0]) <= 'z') || !(chfrom[1] >= '1' && chfrom[1] <= '9')){
            std::cout<< "Illegal move. Please try again." << std::endl;
            continue;
        }
        if(!(tolower(chto[0]) >= 'a' && tolower(chto[0]) <= 'z') || !(chto[1] >= '1' && chto[1] <= '9')){
            std::cout<< "Illegal move. Please try again." << std::endl;
            continue;
        }
        chfrom[0] = tolower(chfrom[0]);
        chto[0] = tolower(chto[0]);
        int from = (8 - (chfrom[1] - '0')) * 8 + (chfrom[0] - 'a');
        int to = (8 - (chto[1] - '0')) * 8 + (chto[0] - 'a');
        if(!turn){
            bool legal_move = make_move_white(white_p, black_p, from, to, in_check);
            if(!legal_move){ 
                std::cout<< "Illegal move. Please try again." << std::endl;
                continue;
            }
            turn = !turn;
        }else{
            bool legal_move = make_move_black(white_p, black_p, from, to, in_check);
            if(!legal_move){ 
                std::cout<< "Illegal move. Please try again." << std::endl;
                continue;
            }
            turn = !turn;
        }
        display_board(white_p, black_p);
    }
    return 0;
}