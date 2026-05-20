#include <bits/stdc++.h>
#include <sstream>
#include <string>
#include <atomic>
#include <thread>
#include <chrono>
using namespace std;

#include "chess.hpp"
using namespace chess;

#include "bot.hpp"
extern std::atomic<bool> stop;

void setBoard(const string& line, Board& board) {
  istringstream ss(line);
  string token;
  ss >> token;

  if (token == "startpos") {
    board.setFen(constants::STARTPOS);
  } else if (token == "fen") {
    string fen;
    while (ss >> token && token != "moves") {
      fen += token + " ";
    }
    board.setFen(fen);
  }

  if (token == "moves") {
    while (ss >> token) {
      Move mv = uci::uciToMove(board, token);
      board.makeMove(mv);
    }
  }
}

void parseGo(const std::string& line, Board& board, int& thinkMs) {
  std::istringstream ss(line);
  std::string token;
  ss >> token; // consume "go"

  thinkMs = 1000; // default

  while (ss >> token) {
    if (token == "movetime") {
      ss >> thinkMs;
    } else if (token == "infinite") {
      thinkMs = INT_MAX;
    } else if (token == "wtime" && board.sideToMove() == Color::WHITE) {
      int t; ss >> t;
      thinkMs = t / 3;
    } else if (token == "btime" && board.sideToMove() == Color::BLACK) {
      int t; ss >> t;
      thinkMs = t / 3;
    }
  }

  stop = false;
}

int main() {
  string command;
  Board board;

  while (true) {
    cin >> command;

    if (command == "isready") {
      cout << "readyok" << endl;

    } else if (command == "quit") {
      return 0;

    } else if (command == "uci") {
      cout << "id name MyBot" << endl;
      cout << "id author Me" << endl;
      cout << "uciok" << endl;

    } else if (command == "ucinewgame") {
      board.setFen(constants::STARTPOS);

    } else if (command == "position") {
      string c;
      getline(cin, c);
      setBoard(c, board);

    } else if (command == "board") {
      cout << board << endl;

    } else if (command == "go") {
      string c;
      int thinkMs;
      getline(cin, c);
      parseGo(c, board, thinkMs);

      int s = (board.sideToMove() == Color::WHITE) ? 0 : 1;

      // Run the search in a background thread
      chess::Move result = chess::Move::NULL_MOVE;
      std::thread searchThread([&]() {
        result = searchmove(board, thinkMs, s);
      });

      // Let it think for thinkMs, then signal it to stop
      if (thinkMs != INT_MAX) {
        std::this_thread::sleep_for(std::chrono::milliseconds(thinkMs));
        stop = true;
      }

      searchThread.join();

      cout << "bestmove " << uci::moveToUci(result) << endl;
      board.makeMove(result);
    }
  }

  return 0;
}
