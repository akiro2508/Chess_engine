#pragma once

extern U64 king_attack[64];
extern U64 queen_attack[64];
extern U64 bishop_attack[64];
extern U64 knight_attack[64];
extern U64 rook_attack[64]; 
extern U64 pawn_attack[2][64];

void attack_pos_king();
void attack_pos_pawn();
void attack_pos_knight();
void attack_pos_bishop();
void attack_pos_rook();
void attack_pos_queen();

