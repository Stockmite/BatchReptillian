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
typedef struct {

    Square Og;
    Square Dest;

    Piece Promotion;

    bool SpecialMoveFlag;

} moveInfo;

struct mNode {

    move m;
    struct mNode* ptr;

};

typedef struct mNode moveNode;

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

move RegisterMoveInfo(Square PieceSquare, Square Dest, Piece Promotion) {

    moveInfo info;

    info.Og = PieceSquare; info.Dest = Dest;

    info.Promotion = Promotion;
    
    info.SpecialMoveFlag = (Promotion == Citizen) ? false : true;

    return GenerateMove(info);

}

BitBoard FilterIllegalAttacks(BitBoard AttackMask, Square location, Board Position, Side s) {
    //Assumes the piece in question is NOT the king!

    BitBoard ValidSquares = ~NoSquares;
    BitBoard PieceBB = SquareBB(location);

    Square KingSquare = log2(Position.Sides[s] & Position.Kings);

    Position.Sides[s] &= ~PieceBB;
    BitBoard Attackers = IsInCheck(s, Position);

    if (GetPopCount(Attackers) > 1) {return NoSquares;}
    else if (!Attackers) {return AttackMask;}

    ValidSquares = Attackers;

    BitBoard RayToAttacker = TraceRay(KingSquare, log2(Attackers));

    ValidSquares |= RayToAttacker;

    return AttackMask & ValidSquares;

}

void GetMovesFromMask(moveList* MoveBuff, Square PieceSquare, BitBoard Mask) {

    for (int ind = 0; Mask; ind++) {

        BitBoard DestSquare = GetLSB(Mask);

        short DestVal = log2(DestSquare);

        MoveBuff[ind] = RegisterMoveInfo(PieceSquare, DestVal, Citizen); Mask ^= DestSquare;


    }

}

void GetPromotions(moveList* MoveBuff, Square PawnSquare, BitBoard Mask) {

    for (int ind = 0; Mask; ind++) {

        BitBoard DestSquare = GetLSB(Mask);

        Square Dest = log2(DestSquare);

        for (Piece Promotion = Rook; Promotion < Queen+1; Promotion++) {

            MoveBuff[ind] = RegisterMoveInfo(PawnSquare, Dest, Promotion);

        }

         Mask ^= DestSquare;

    }

}

bool HasPawnMoved(short pawnf, Side s, Board Position) {

    int pawnshift = 8 * (1 - s);

    return (bool)((1 << pawnf) & (Position.UnmovedPawns >> pawnshift));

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

void RegisterEnPassant(Square PawnSquare, Board Position, Side s, move* EnPassant, short file) {

    short pfile = GetSquareFile(PawnSquare);

    BitBoard OppPawns = (Position.Pawns) & Position.Sides[1 - s];
    unsigned short RelativeUp = (N + ((1-s)*(2*S)));

    BitBoard EnPassantCheck = (s) ? (OppPawns << 8) : (OppPawns >> 8);
    
    EnPassantCheck &= Position.PreviousPawnPlacement;
    EnPassantCheck &= FileLookup[file];

    move PotentialEnPassant = RegisterMoveInfo(PawnSquare, PawnSquare+(file-pfile)+RelativeUp, Citizen);

    *EnPassant = (EnPassantCheck) ? PotentialEnPassant : NullMove;

}

void PawnMoves(Square PawnSquare, Board Position, Side s, move CandidateMoves[MaxPawn]) {

    unsigned short RelativeUp = (N + ((1-s)*(2*S)));

    int finalrank = 1 + (5 * s);

    BitBoard OppPieces = Position.Sides[s];

    BitBoard Blockers = GetAllPieces(Position);
    BitBoard PawnSightline = NoSquares;

    if (HasPawnMoved(GetSquareFile(PawnSquare), s, Position)) {
        PawnSightline = RayAttack(PawnSquare, Blockers | SquareBB(PawnSquare+(2*RelativeUp)), RelativeUp);
    } else {PawnSightline = RayAttack(PawnSquare, Blockers | SquareBB(PawnSquare+RelativeUp), RelativeUp);}

    BitBoard GeneralPawnMask = (PawnAttacks(PawnSquare, s) & OppPieces) | (PawnSightline & ~GetAllPieces(Position));

    if (GetSquareRank(PawnSquare) != finalrank) {GetMovesFromMask(CandidateMoves, PawnSquare, GeneralPawnMask);}
    else {GetPromotions(CandidateMoves, PawnSquare, GeneralPawnMask);}

    RegisterEnPassant(PawnSquare, Position, s, CandidateMoves+2, GetSquareFile(PawnSquare)+1);
    RegisterEnPassant(PawnSquare, Position, s, CandidateMoves+2, GetSquareFile(PawnSquare)-1);

}

void RegisterCastling(Square KingSquare, Board Position, Side s, move* CastlingMoves) {

    char RelevantHistory = (s) ? Position.CastlingRights >> 4 : Position.CastlingRights & 0xF;

    BitBoard KingSide = RayAttack(KingSquare, EmptyBoard, E);
    BitBoard QueenSide = RayAttack(KingSquare, EmptyBoard, W);
    
    BitBoard AllAttacks = GetAllAttacks((1-s), Position);
    BitBoard AllPieces = GetAllPieces(Position);

    if (RelevantHistory & 2) {

        if (!(AllAttacks & KingSide & AllPieces)) {
            CastlingMoves[0] = RegisterMoveInfo(KingSquare, KingSquare+(2*E), Citizen);
        }
        if (!(AllAttacks & QueenSide & AllPieces)) {
            CastlingMoves[1] = RegisterMoveInfo(KingSquare, KingSquare+(2*W), Citizen);
        }
    }

}

void KingMoves(Square KingSquare, Board Position, Side s, move CandidateMoves[MaxKing]) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard KingMask = KingAttacks(KingSquare, GetAllPieces(Position));

    KingMask &= ~FriendlyPieces;
    KingMask &= ~GetAllAttacks(s, Position);

    GetMovesFromMask(CandidateMoves, KingSquare, KingMask);
    RegisterCastling(KingSquare, Position, s, CandidateMoves+6);

}