#include "bitboard.h"

typedef struct {
    BitBoard Kings;
    BitBoard Queens;
    BitBoard Knights;
    BitBoard Bishops;
    BitBoard Rooks;
    BitBoard Pawns;

    BitBoard White;
    BitBoard Black;

    BitBoard UnmovedPieces;
    BitBoard PreviousPiecePlacement;

} Board;

BitBoard KingAttacks(Board Position, Square KingSquare) {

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

