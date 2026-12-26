#include <stdbool.h>

#include <math.h>

#include "pieces.h"
#include "board.h"

typedef short move;

typedef move* moveList;

#define NullMove 0

#define MaxKnight 8
#define MaxKing 8
#define MaxPawn 12
#define MaxRook 14
#define MaxBishop 13
#define MaxQueen 27

#define Rank7 6
#define Rank2 1
typedef struct {

    Square Og;
    Square Dest;

    Piece Promotion;

    bool SpecialMoveFlag;

} moveInfo;

move GenerateMove(moveInfo info) {

    move NewMove = 0;

    NewMove |= (info.Og << 10);
    NewMove |= (info.Dest << 5);

    NewMove |= (info.Promotion << 2);

    NewMove = (info.SpecialMoveFlag) ? (NewMove | 1) : NewMove;

    return NewMove;

}

moveInfo ExtractMoveInfo (move m) {

    moveInfo info;

    info.Og = ((m & 0xFC00) >> 10);
    info.Dest = ((m & 0x3F0) >> 5);

    info.Promotion = ((m & 0xC) >> 2);

    info.SpecialMoveFlag = (m & 1) ? true : false;

    return info;

}

void GetMovesFromMask(moveList* MoveBuff, Square PieceSquare, BitBoard Mask) {

    for (int ind = 0; Mask; ind++) {

        BitBoard DestSquare = GetLSB(Mask);
        
        moveInfo info;

        info.Og = PieceSquare; info.Dest = log2(DestSquare);

        info.Promotion = 0; info.SpecialMoveFlag = false;

        MoveBuff[ind] = GenerateMove(info); Mask ^= DestSquare;


    }

}

//I'm not sure if there's more benefit to writing a function that generates moves for all knights
//in the position or just one
void KnightMoves(Square KnightSquare, Board Position, Side s, move CandidateMoves[MaxKnight]) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard KnightMask = KnightAttacks(KnightSquare) & ~FriendlyPieces;

    GetMovesFromMask(CandidateMoves, KnightSquare, KnightMask);

}

void RookMoves(Square RookSquare, Board Position, Side s, move CandidateMoves[MaxRook]) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard RookMask = RookAttacks(RookSquare, GetAllPieces(Position));
    RookMask &= ~FriendlyPieces;

    GetMovesFromMask(CandidateMoves, RookSquare, RookMask);

}

void BishopMoves(Square BishopSquare, Board Position, Side s, move CandidateMoves[MaxBishop]) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard BishopMask = BishopAttacks(BishopSquare, GetAllPieces(Position));
    BishopMask &= ~FriendlyPieces;

    GetMovesFromMask(CandidateMoves, BishopSquare, BishopMask);

}

void QueenMoves(Square QueenSquare, Board Position, Side s, move CandidateMoves[MaxQueen]) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard QueenMask = BishopAttacks(QueenSquare, GetAllPieces(Position));
    QueenMask &= ~FriendlyPieces;

    GetMovesFromMask(CandidateMoves, QueenSquare, QueenMask);

}

void PawnMoves(Square PawnSquare, Board Position, Side s, move CandidateMoves[MaxPawn]) {

    //I cannot come up with anything better than this in less than 2 hours T-T

    unsigned short RelativeUp = (s == White) ? N : S;
    int pawnshift = (s == White) ? 0 : 8;

    BitBoard OppPieces = Position.Sides[s];

    BitBoard Blockers = GetAllPieces(Position);
    BitBoard PawnSightline = NoSquares;

    short pawnf = GetSquareFile(PawnSquare);

    if ((1 << pawnf) & (Position.UnmovedPawns >> pawnshift)) {
        PawnSightline = RayAttack(PawnSquare, Blockers, RelativeUp);
    } else {PawnSightline = RayAttack(PawnSquare, Blockers | SquareBB(PawnSquare+RelativeUp), RelativeUp);}

    BitBoard GeneralPawnMask = (PawnAttacks(PawnSquare, s) & OppPieces) | (PawnSightline & ~GetAllPieces(Position));

}

void KingMoves(Square KingSquare, Board Position, Side s, move CandidateMoves[MaxKing]) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard KingMask = KingAttacks(KingSquare, GetAllPieces(Position));

    KingMask &= ~FriendlyPieces;
    KingMask &= ~GetAllAttacks(s, Position);

    GetMovesFromMask(CandidateMoves, KingSquare, KingMask);

}