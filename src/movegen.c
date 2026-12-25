#include <stdbool.h>

#include <math.h>

#include "pieces.h"
#include "board.h"

typedef short move;

typedef move* moveList;

#define NullMove 0

#define MaxKnight 8
#define MaxKing 8
#define MaxPawn 4
#define MaxRook 14
#define MaxBishop 13
#define MaxQueen 27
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
moveList KnightMoves(Square KnightSquare, Board Position, Side White) {

    move CandidateMoves[MaxKnight] = {NullMove};

    BitBoard FriendlyPieces = (White) ? Position.White : Position.Black;

    BitBoard KnightMask = KnightAttacks(KnightSquare) | FriendlyPieces;

    GetMovesFromMask(CandidateMoves, KnightSquare, KnightMask);

    return CandidateMoves;

}

moveList RookMoves(Square RookSquare, Board Position, Side White) {

    move CandidateMoves[MaxRook] = {NullMove};

    BitBoard FriendlyPieces = (White) ? Position.White : Position.Black;

    BitBoard RookMask = RookAttacks(RookSquare, Position.White | Position.Black) | FriendlyPieces;

    GetMovesFromMask(CandidateMoves, RookSquare, RookMask);

    return CandidateMoves;

}

moveList BishopMoves(Square BishopSquare, Board Position, Side White) {

    move CandidateMoves[MaxBishop] = {NullMove};

    BitBoard FriendlyPieces = (White) ? Position.White : Position.Black;

    BitBoard BishopMask = BishopAttacks(BishopSquare, Position.White | Position.Black) | FriendlyPieces;

    GetMovesFromMask(CandidateMoves, BishopSquare, BishopMask);

    return CandidateMoves;

}

moveList QueenMoves(Square QueenSquare, Board Position, Side White) {

    move CandidateMoves[MaxQueen] = {NullMove};

    BitBoard FriendlyPieces = (White) ? Position.White : Position.Black;

    BitBoard QueenMask = BishopAttacks(QueenSquare, Position.White | Position.Black) | FriendlyPieces;

    GetMovesFromMask(CandidateMoves, QueenSquare, QueenMask);

    return CandidateMoves;

}