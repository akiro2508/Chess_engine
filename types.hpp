#pragma once

#include <iostream>
#define U64 unsigned long long

extern U64 king_attack[64];
extern U64 queen_attack[64];
extern U64 bishop_attack[64];
extern U64 knight_attack[64];
extern U64 rook_attack[64];
extern U64 pawn_attack[2][64];

extern U64 bitboards[3];

void bitboard(U64 board);