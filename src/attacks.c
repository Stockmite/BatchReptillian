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
    
    BitBoard ValidAttacks = 0ull;

    ValidAttacks |= IsValidDestination(KingSquare+NE, KingSquare);

}

