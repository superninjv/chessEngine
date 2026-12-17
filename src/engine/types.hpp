#pragma once
#include <cstdint>
#include <bit>

// ALL types are labeled <what they are><how many bits they are>

// each piece is 1 BYTE
using Piece8 = uint8_t;
// define them
constexpr Piece8 EMPTY = 0;
constexpr Piece8 WPAWN = 1;
constexpr Piece8 WKNIGHT = 2;
constexpr Piece8 WBISHOP = 3;
constexpr Piece8 WROOK = 4;
constexpr Piece8 WQUEEN = 5;
constexpr Piece8 WKING = 6;
constexpr Piece8 BPAWN = 7;
constexpr Piece8 BKNIGHT = 8;
constexpr Piece8 BBISHOP = 9;
constexpr Piece8 BROOK = 10;
constexpr Piece8 BQUEEN = 11;
constexpr Piece8 BKING = 12;

// define a square and null square
using Square8 = uint8_t;
constexpr Square8 NULLSQUARE8 = 64;

// Moves
using Move16 = uint16_t;
constexpr Move16 NULLMOVE = 0;

// pack a standard 16 bit move, including 4 free bits for promo
// further explanation for self when i forget this: casts to
// into the Move16 type, shifts it 6 left then inserts from
// at the beginning with bitwise or
constexpr Move16 makeMove( Square8 from, Square8 to ) {
    return( static_cast<Move16>( to ) << 6 ) | from;
}

// make a move with a promotion, only eligeble when a pawn moves
// into row 1 or row 8 from the opposite side it began. It is
// separate so that we dont have to move a bunch of promo bits in and
// out for the majority of moves where this does not happen
constexpr Move16 makePromoMove( Square8 from, Square8 to, Piece8 promo ) {
    return ( static_cast<Move16>( promo ) << 12 ) | ( static_cast<Move16>( to ) << 6 ) | from;
}

// extract moves and promotions from packed Move16
// just and the first part with all 1's there ( 63 works )
constexpr Square8 moveFrom( Move16 m ) { return m & 63; }
// and with the second set of six bits
constexpr Square8 moveTo( Move16 m ) { return ( m >> 6 ) & 63; }
// and with the promo part
constexpr Piece8 movePromo( Move16 m ) { return ( m >> 12 ) & 15; }




