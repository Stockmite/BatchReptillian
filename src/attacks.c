#include "bitboard.h"

typedef enum {Black,White} Side;

typedef enum {Pawn, Rook, Knight, Bishop, Queen, King} Piece;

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
    BitBoard PreviousPawnPlacement;

} Board;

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

BitBoard SlidingPieceXRay(Square PieceSquare, Piece PieceType) {

    BitBoard XRay = 0ull;

    short File = GetSquareFile(PieceSquare);
    short Rank = (PieceSquare-File)/8;

    switch (PieceType) {
        case Rook:
            XRay |= (FileLookup[File] | RankLookup[Rank]);
            break;
        case Bishop:
            XRay |= (DiagonalLookup[PieceSquare] | AntiDLookup[PieceSquare]);
            break;
        case Queen:
            XRay |= (FileLookup[File] | RankLookup[Rank]);
            XRay |= (DiagonalLookup[PieceSquare] | AntiDLookup[PieceSquare]);
            break;
    }

    return XRay ^ SquareBB(PieceSquare);

}

BitBoard PawnAttacks(Square PawnSquare, Side PawnSide) {

    unsigned short RelativeUp = (PawnSide == White) ? N : S;

    return SquareBB(PawnSquare+RelativeUp+E) | SquareBB(PawnSquare+RelativeUp+W);

}

BitBoard RookAttacks() {

    return 0ull;

}