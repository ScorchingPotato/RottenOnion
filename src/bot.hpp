#pragma once
#include "chess.hpp"
#include <atomic>

// removed: extern std::atomic<bool> stop;

double eval(chess::Board& board);
double minimax(chess::Board& board, double alpha, double beta, int t, int s, int d);
chess::Move searchmove(chess::Board& board, int t, int s);
