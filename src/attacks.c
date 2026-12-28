#include "bitboard.h"

#include <math.h>

#include <stdbool.h>

#define SideCount 2

#ifndef Board
    typedef struct {
    BitBoard Kings;
    BitBoard Queens;
    BitBoard Knights;
    BitBoard Bishops;
    BitBoard Rooks;
    BitBoard Pawns;

    BitBoard Sides[SideCount];

    unsigned char CastlingRights;
    
    int UnmovedPawns;
    BitBoard PreviousPawnPlacement;

} Board;

#endif

#ifndef LLU
    typedef unsigned long long LLU;
#endif

#ifndef GetAllPieces
    BitBoard GetAllPieces(Board Position) {return Position.Sides[White] | Position.Sides[Black];}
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

    return IsValidDestination(PawnSquare+RelativeUp+E, PawnSquare) | IsValidDestination(PawnSquare+RelativeUp+W, PawnSquare);

}

BitBoard RookAttacks(Square RookSquare, BitBoard AllPieces) {

    return CalculateAim(RookSquare, AllPieces, Rook);

}

BitBoard BishopAttacks(Square BishopSquare, BitBoard AllPieces) {

    return CalculateAim(BishopSquare, AllPieces, Bishop);

}

BitBoard QueenAttacks(Square QueenSquare, BitBoard AllPieces) {

    return RookAttacks(QueenSquare, AllPieces) | BishopAttacks(QueenSquare, AllPieces);

}

BitBoard GetAttackFromPiece(Side s, BitBoard AllPieces, Piece SpecificPiece, BitBoard PieceLocation) {

    Square location = log2(PieceLocation);

    switch (SpecificPiece) {

        case Knight:
            return KnightAttacks(location);
            break;
        case Pawn:
            return PawnAttacks(location, s);
            break;
        case King:
            return KingAttacks(location);
            break;
        case Bishop:
            return BishopAttacks(location, AllPieces);
            break;
        case Rook:
            return RookAttacks(location, AllPieces);
            break;
        case Queen:
            return QueenAttacks(location, AllPieces);
            break;

    }

}

BitBoard GetAllAttacksForPiece(Side s, Board Position, Piece SpecificPiece) {

    BitBoard TotalAttackMask = NoSquares;

    BitBoard AllPieces = Position.Sides[White] | Position.Sides[Black];
    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard ChosenPieces = EmptyBoard;

    switch (SpecificPiece) {

        case Knight:
            ChosenPieces = Position.Knights & FriendlyPieces;
            break;
        case Pawn:
            ChosenPieces = Position.Pawns & FriendlyPieces;
            break;
        case King:
            ChosenPieces = Position.Kings & FriendlyPieces;
            break;
        case Bishop:
            ChosenPieces = Position.Bishops & FriendlyPieces;
            break;
        case Rook:
            ChosenPieces = Position.Rooks & FriendlyPieces;
            break;
        case Queen:
            ChosenPieces = Position.Queens & FriendlyPieces;
            break;

    }

    while (ChosenPieces) {

        BitBoard PieceOnSquare = GetLSB(ChosenPieces);

        TotalAttackMask |= GetAttackFromPiece(s, AllPieces, SpecificPiece, PieceOnSquare);

        ChosenPieces ^= PieceOnSquare;

    }

    return TotalAttackMask;

}

BitBoard GetAllAttacks(Side s, Board Position) {

    BitBoard AllAttacks = NoSquares;

    for (Piece unit = Rook; unit < Pawn+1; unit++) {

        AllAttacks |= GetAllAttacksForPiece(s, Position, unit);

    }

    return AllAttacks;

}

bool IsInCheck(Side s, Board Position) {

    Square KingSquare = log2(Position.Sides[s] & Position.Kings);
    BitBoard AllPieces = GetAllPieces(Position);
    BitBoard OppPieces = Position.Sides[1-s];

    BitBoard KnightAim = KnightAttacks(KingSquare);
    BitBoard BishopAim = BishopAttacks(KingSquare, AllPieces);
    BitBoard RookAim = RookAttacks(KingSquare, AllPieces);
    BitBoard PawnAim = PawnAttacks(KingSquare, s);
    BitBoard QueenAim = RookAim | BishopAim;

    KnightAim &= (Position.Knights & OppPieces);
    RookAim &= (Position.Rooks & OppPieces);
    BishopAim &= (Position.Bishops & OppPieces);
    PawnAim &= (Position.Pawns & OppPieces);
    QueenAim &= (Position.Queens & OppPieces);

    if (KnightAim || RookAim || BishopAim || PawnAim || QueenAim) {return true;}

    return false;

}