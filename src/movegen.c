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

//I'm not sure if there's more benefit to writing a function that generates moves for all knights
//in the position or just one
moveList KnightMoves(Square KnightSquare, Board Position, Side White) {

    move CandidateMoves[MaxKnight] = {NullMove};

    BitBoard FriendlyPieces = (White) ? Position.White : Position.Black;

    BitBoard KnightMask = KnightAttacks(KnightSquare) | FriendlyPieces;

    for (int ind = 0; KnightMask; ind++) {

        BitBoard DestSquare = GetLSB(KnightMask);
        
        moveInfo info;

        info.Og = KnightSquare; info.Dest = log2(DestSquare);

        info.Promotion = 0; info.SpecialMoveFlag = false;

        CandidateMoves[ind] = GenerateMove(info); KnightMask ^= DestSquare;


    }

}