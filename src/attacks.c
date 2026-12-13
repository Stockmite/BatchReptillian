typedef unsigned long long BitBoard;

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

BitBoard KingAttacks(Board Position) {
    
}

