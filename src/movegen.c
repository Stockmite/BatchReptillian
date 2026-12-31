#include <stdbool.h>

#include <math.h>

#include "pieces.h"
#include "board.h"
#include "misc.h"

typedef short move;

typedef move* moveList;

#define NullMove 0

#define MaxKnight 8
#define MaxKing 8
#define MaxPawn 12
#define MaxRook 14
#define MaxBishop 13
#define MaxQueen 27

#define IsNormalMove false
#define IsEnPassant true
#define IsCastle true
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

    info.Promotion = ((m & 0xE) >> 1);

    info.SpecialMoveFlag = (m & 1) ? true : false;

    return info;

}

move RegisterMoveInfo(Square PieceSquare, Square Dest, Piece Promotion, bool SpecialMoveFlag) {

    moveInfo info;

    info.Og = PieceSquare; info.Dest = Dest;

    info.Promotion = Promotion;

    info.SpecialMoveFlag = SpecialMoveFlag;

    return GenerateMove(info);

}

void RegisterMoveNode(pMoveNode CurNodePtr, Square PieceSquare, Square Dest, Piece Promotion, bool IsSpecialMove) {

    CurNodePtr->m = RegisterMoveInfo(PieceSquare, Dest, Promotion, IsSpecialMove);
        
    moveNode NewNode = GenerateNewNode();

    CurNodePtr->ptr = &NewNode;

}

void MovePiece(moveInfo info, Board* Position) {

    Position->PreviousPawnPlacement = Position->PieceBitBoards[Pawn];

    Side s = (SquareBB(info.Og) & Position->Sides[White]) ? White : Black;
    
    Piece PieceBeingMoved = Position->PiecePerSquare[info.Og];

    DestroyPiece(info.Og, Position, s);
    DestroyPiece(info.Dest, Position, s);

    CreatePiece(info.Dest, Position, s, PieceBeingMoved);

    BitBoard AffectedSquares = SquareBB(info.Og) | SquareBB(info.Dest);
    AffectedSquares &= 0x91FF00000000FF91ull;

    Position->CastlingRights &= (((AffectedSquares&Rank8)>>56) | ((AffectedSquares&Rank1)<<8));
    Position->UnmovedPawns &= (((AffectedSquares&Rank2)>>8) | ((AffectedSquares&Rank7)>>40));

}

void ExecuteMove(move m, Board* Position) {

    moveInfo info = ExtractMoveInfo(m);

    MovePiece(info, Position);

    BitBoard OgBB = SquareBB(info.Og);

    Side s = (OgBB & Position->Sides[White]) ? White : Black;

    Piece PieceBeingMoved = Position->PiecePerSquare[info.Og];

    if (info.SpecialMoveFlag) {

        switch (PieceBeingMoved) {
            case (Pawn):
                short RelativeUp = (N + ((1-s)*(2*S)));

                DestroyPiece(info.Dest-RelativeUp, Position, s);
                break;

            case (King):

                short rookr = GetSquareRank(info.Dest);

                moveInfo rmInfo;

                rmInfo.Og = (info.Dest == (8*rookr)+c1) ? (8*rookr)+a1 : (8*rookr)+h1;
                rmInfo.Dest = (info.Dest == (8*rookr)+c1) ? (8*rookr)+d1 : (8*rookr)+f1;
                rmInfo.Promotion = Rook; rmInfo.SpecialMoveFlag = false;

                MovePiece(rmInfo, Position);

                break;

        }

    }

}

BitBoard FilterIllegalAttacks(BitBoard AttackMask, Square location, Board Position, Side s) {
    //Assumes the piece in question is NOT the king!

    BitBoard ValidSquares = ~NoSquares;
    BitBoard PieceBB = SquareBB(location);

    Square KingSquare = log2(Position.Sides[s] & Position.PieceBitBoards[King]);

    Position.Sides[s] &= ~PieceBB;
    BitBoard Attackers = IsInCheck(s, Position);

    if (GetPopCount(Attackers) > 1) {return NoSquares;}
    else if (!Attackers) {return AttackMask;}

    ValidSquares = Attackers;

    BitBoard RayToAttacker = TraceRay(KingSquare, log2(Attackers));

    ValidSquares |= RayToAttacker;

    return AttackMask & ValidSquares;

}

moveNode GetMovesFromMask(Square PieceSquare, BitBoard Mask, Piece PieceType) {

    moveNode StartingNode = GenerateNewNode();
    pMoveNode CurNodePtr = &StartingNode;

    while (Mask) {

        BitBoard DestSquare = GetLSB(Mask);

        short DestVal = log2(DestSquare);

        if ((PieceType == Pawn) && (DestSquare & (Rank1|Rank8))) {

            for (Piece Promotion = Rook; Promotion < Queen+1; Promotion++) {

            RegisterMoveNode(CurNodePtr, PieceSquare, DestVal, Promotion, IsNormalMove);

            Mask ^= DestSquare; continue;

        }

        }

        RegisterMoveNode(CurNodePtr, PieceSquare, DestVal, PieceType, IsNormalMove); Mask ^= DestSquare;

    }

    return StartingNode;

}

bool HasPawnMoved(short pawnf, Side s, Board Position) {

    int pawnshift = 8 * (1 - s);

    return (bool)((1 << pawnf) & (Position.UnmovedPawns >> pawnshift));

}

moveNode KnightMoves(Square KnightSquare, Board Position, Side s) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard KnightMask = KnightAttacks(KnightSquare) & ~FriendlyPieces;

    KnightMask = FilterIllegalAttacks(KnightMask, KnightSquare, Position, s);

    return GetMovesFromMask(KnightSquare, KnightMask, Knight);

}

moveNode RookMoves(Square RookSquare, Board Position, Side s) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard RookMask = RookAttacks(RookSquare, GetAllPieces(Position));
    RookMask &= ~FriendlyPieces;

    RookMask = FilterIllegalAttacks(RookMask, RookSquare, Position, s);

    return GetMovesFromMask(RookSquare, RookMask, Rook);

}

moveNode BishopMoves(Square BishopSquare, Board Position, Side s) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard BishopMask = BishopAttacks(BishopSquare, GetAllPieces(Position));
    BishopMask &= ~FriendlyPieces;

    BishopMask = FilterIllegalAttacks(BishopMask, BishopSquare, Position, s);

    return GetMovesFromMask(BishopSquare, BishopMask, Bishop);

}

moveNode QueenMoves(Square QueenSquare, Board Position, Side s) {

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard QueenMask = BishopAttacks(QueenSquare, GetAllPieces(Position));
    QueenMask &= ~FriendlyPieces;

    QueenMask = FilterIllegalAttacks(QueenMask, QueenSquare, Position, s);

    return GetMovesFromMask(QueenSquare, QueenMask, Queen);

}

void RegisterEnPassant(Square PawnSquare, Board Position, Side s, pMoveNode EnPassant, short file) {

    short pfile = GetSquareFile(PawnSquare);

    BitBoard OppPawns = (Position.PieceBitBoards[Pawn]) & Position.Sides[1 - s];
    short RelativeUp = (N + ((1-s)*(2*S)));

    BitBoard EnPassantCheck = (s) ? (OppPawns << 16) : (OppPawns >> 16);
    
    EnPassantCheck &= Position.PreviousPawnPlacement;
    EnPassantCheck &= FileLookup[file];

    Square EnPassantSquare = PawnSquare+(file-pfile)+RelativeUp;
    
    DestroyPiece(EnPassantSquare-RelativeUp, &Position, s);
    if (FilterIllegalAttacks(SquareBB(EnPassantSquare), PawnSquare, Position, s)) {

        RegisterMoveNode(EnPassant, PawnSquare, EnPassantSquare, Pawn, IsEnPassant);

    }

}

moveNode PawnMoves(Square PawnSquare, Board Position, Side s) {

    moveNode StartingNode = GenerateNewNode();
    pMoveNode CurNodePtr = &StartingNode;

    short RelativeUp = (N + ((1-s)*(2*S)));

    BitBoard OppPieces = Position.Sides[s];

    BitBoard Blockers = GetAllPieces(Position);
    BitBoard PawnSightline = NoSquares;

    if (HasPawnMoved(GetSquareFile(PawnSquare), s, Position)) {
        PawnSightline = RayAttack(PawnSquare, Blockers | SquareBB(PawnSquare+(2*RelativeUp)), RelativeUp);
    } else {PawnSightline = RayAttack(PawnSquare, Blockers | SquareBB(PawnSquare+RelativeUp), RelativeUp);}

    BitBoard GeneralPawnMask = (PawnAttacks(PawnSquare, s) & OppPieces) | (PawnSightline & ~GetAllPieces(Position));
    GeneralPawnMask = FilterIllegalAttacks(GeneralPawnMask, PawnSquare, Position, s);

    StartingNode = GetMovesFromMask(PawnSquare, GeneralPawnMask, Pawn);

    GetFinalNode(CurNodePtr);

    RegisterEnPassant(PawnSquare, Position, s, CurNodePtr, GetSquareFile(PawnSquare)+1);
    RegisterEnPassant(PawnSquare, Position, s, CurNodePtr, GetSquareFile(PawnSquare)-1);

}

void RegisterCastling(Square KingSquare, Board Position, Side s, pMoveNode CastlingMoves) {

    char RelevantHistory = (s) ? Position.CastlingRights >> 8 : Position.CastlingRights & 0xFF;

    BitBoard KingSide = RayAttack(KingSquare, EmptyBoard, E);
    BitBoard QueenSide = RayAttack(KingSquare, EmptyBoard, W);
    
    BitBoard AllAttacks = GetAllAttacks((1-s), Position);
    BitBoard AllPieces = GetAllPieces(Position);

    if (RelevantHistory & 2) {

        int kingr = GetSquareRank(KingSquare);

        if (!(AllAttacks & KingSide & AllPieces)) {
            RegisterMoveNode(CastlingMoves, KingSquare, (kingr*8)+c1, King, IsCastle);
        }
        if (!(AllAttacks & QueenSide & AllPieces)) {
            RegisterMoveNode(CastlingMoves, KingSquare, (kingr*8)+g1, King, IsCastle);
        }
    }

}

moveNode KingMoves(Square KingSquare, Board Position, Side s) {

    moveNode StartingNode = GenerateNewNode();
    pMoveNode CurNodePtr = &StartingNode;

    BitBoard FriendlyPieces = Position.Sides[s];

    BitBoard KingMask = KingAttacks(KingSquare, GetAllPieces(Position));

    KingMask &= ~FriendlyPieces;
    KingMask &= ~GetAllAttacks(s, Position);

    StartingNode = GetMovesFromMask(KingSquare, KingMask, King);
    GetFinalNode(CurNodePtr);

    RegisterCastling(KingSquare, Position, s, CurNodePtr);

    return StartingNode;

}

moveNode GetMovesForPiece(Board Position, Side s, Square location) {

    Piece PieceType = Position.PiecePerSquare[location];

    switch (PieceType) {
        case Knight:
            return KnightMoves(location, Position, s);
        case Pawn:
            return PawnMoves(location, Position, s);
        case Rook:
            return RookMoves(location, Position, s);
        case Bishop:
            return BishopMoves(location, Position, s);
        case Queen:
            return QueenMoves(location, Position, s);
        case King:
            return KingMoves(location, Position, s);
        default:
            return GenerateNewNode();
    }

}

moveNode GetAllLegalMoves(Board Position, Side s) {

    moveNode StartingNode = GenerateNewNode();
    pMoveNode CurNodePtr = &StartingNode;

    while (Position.Sides[s]) {

        BitBoard PieceBBSquare = GetLSB(Position.Sides[s]);

        Square PieceSquare = log2(PieceBBSquare);

        moveNode PieceMovesNode = GetMovesForPiece(Position, s, PieceSquare);

        CurNodePtr->ptr = &PieceMovesNode;

        GetFinalNode(CurNodePtr); Position.Sides[s] ^= PieceBBSquare;


    }

    if (StartingNode.ptr == NULL) {return StartingNode;}

    StartingNode = *(StartingNode.ptr);

    return StartingNode;

}