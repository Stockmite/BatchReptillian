#include "bitboard.h"

typedef enum {Black,White} Side;
typedef enum {Pawn, Rook, Knight, Bishop, Queen, King} Piece;

#ifndef Side
    typedef enum {Black,White} Side;
#endif

#ifndef Piece
    typedef enum {Pawn, Rook, Knight, Bishop, Queen, King} Piece;
#endif

#ifndef Board
    typedef struct {
    BitBoard Kings;
    BitBoard Queens;
    BitBoard Knights;
    BitBoard Bishops;
    BitBoard Rooks;
    BitBoard Pawns;

    BitBoard White;
    BitBoard Black;

    unsigned char CastlingRights;
    
    int UnmovedPawns;
    BitBoard PreviousPawnPlacement;

} Board;

#endif

#ifndef LLU
    typedef unsigned long long LLU;
#endif

typedef struct {

    LLU Magics[SquareTotal];
    LLU* KeyMask[SquareTotal];

} MagicsData;

BitBoard KingAttacks(Square KingSquare) {

    //**Might** be faster to just compute all the moves in advance, but oh well
    
    BitBoard ValidAttacks = 0ull;

    ValidAttacks |= IsValidDestination(KingSquare+NE, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+E, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+SE, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+N, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+S, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+NW, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+W, KingSquare);
    ValidAttacks |= IsValidDestination(KingSquare+SW, KingSquare);

    return ValidAttacks;

}

BitBoard KnightAttacks(Square KnightSquare) {

    BitBoard ValidAttacks = 0ull;

    ValidAttacks |= IsValidDestination(KnightSquare+NE+N, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+NW+N, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+SE+S, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+SW+S, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+NE+E, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+SE+E, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+NW+W, KnightSquare);
    ValidAttacks |= IsValidDestination(KnightSquare+SW+W, KnightSquare);

    return ValidAttacks;

}

BitBoard PawnAttacks(Square PawnSquare, Side PawnSide) {

    unsigned short RelativeUp = (PawnSide == White) ? N : S;

    return SquareBB(PawnSquare+RelativeUp+E) | SquareBB(PawnSquare+RelativeUp+W);

}

BitBoard RookAttacks(Square RookSquare, BitBoard AllPieces, MagicsData RMagicsData) {

    BitBoard BlockerMask = GetOccupancyMask(RookSquare, AllPieces, Rook);
    int key = (BlockerMask * RMagicsData.Magics[RookSquare]) >> (64-RookShifts[RookSquare]);

    return RMagicsData.KeyMask[RookSquare][key];

}

BitBoard BishopAttacks(Square BishopSquare, BitBoard AllPieces, MagicsData BMagicsData) {

    BitBoard BlockerMask = GetOccupancyMask(BishopSquare, AllPieces, Bishop);
    int key = (BlockerMask * BMagicsData.Magics[BishopSquare]) >> (64-BishopShifts[BishopSquare]);

    return BMagicsData.KeyMask[BishopSquare][key];

}

BitBoard QueenAttacks(Square QueenSquare, BitBoard AllPieces, MagicsData RMagicsData, MagicsData BMagicsData) {

    return RookAttacks(QueenSquare, AllPieces, RMagicsData) | BishopAttacks(QueenSquare, AllPieces, BMagicsData);

}