#pragma once
#include "types.hpp"
#include <bit>

// board tensor layout
struct ChessIR {
    __uint128_t pieces; // up to 32 pieces, 2 per byte
    uint64_t occupancy; // 1 bit per square is_occupied
    uint8_t state; // 0: side to move( b or w ), 1: white kingside castle
                   // 2: w queenside, 3: bking, 4: bqueen
    Square8 enPassant; // target or null if enPassant
    uint8_t halfmoveClock; // turns since last capture for draw
                           // todo: 4bit hash function for cache
};

// address a piece on the board, accessor
constexpr Piece8 pieceAt( const ChessIR& board, Square8 sq ) {
    // we only store the pieces in order by square. if a piece is taken
    // you zero it, then they fill in order based on occupancy
    uint64_t bit = 1ULL << sq;
    if ( ( board.occupancy & bit ) == 0 ) return EMPTY;
    // count the pieces below target square into index, then return
    // the bits there. Reminder to self: take bit, subtract 1 to set
    // the sq bit to 0 and the ones below it 1, then & it with occupancy
    // to give an integer index for which piece it is, then shift pieces
    // by that ammount and & it with 15, that returns which piece is at
    // that location;
    int index = std::popcount( board.occupancy & ( bit - 1 ) );
    return ( board.pieces >> ( index * 4 ) ) & 15;
}






