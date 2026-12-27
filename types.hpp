#pragma once
#include <cstdint>
#include <map>
#include <vector>
#include <string>
#include <cmath>

const int dx_bishop[4] = {1, 1, -1, -1};
const int dy_bishop[4] = {1, -1, 1, -1};

const int dx_rook[4] = {1, -1, 0, 0};
const int dy_rook[4] = {0, 0, 1, -1};

const int dx_queen[8] = {1, 1, -1, -1, 1, -1, 0, 0};
const int dy_queen[8] = {1, -1, 1, -1, 0, 0, 1, -1};

using U64 = uint64_t;

extern U64 bitboards[3];

void bitboard(U64 board);