#include "bitboard.h"

#ifndef PIECES

    #define PIECES

    typedef struct {
        Piece PieceType;
        Square s;
    } PieceInfo;

    extern void GenerateMagics(Piece PieceType);
    extern void GetMasksPerKeys(LLU MagicsBuff[SquareTotal], Piece PieceType);

    extern BitBoard GetOccupancyMaskFromIndex(int index, BitBoard BaseMask);
    extern BitBoard GetOccupancyMask(Square location, BitBoard AllPieces, Piece PieceType);

    extern LLU GetMagicForSquare(PieceInfo info);
    extern LLU* GetKeyPairForSquare(PieceInfo info, LLU MagicNumber);

    extern BitBoard RayAttack(Square location, BitBoard AllPieces, int Direction);

    extern BitBoard KingAttacks(Square KingSquare);
    extern BitBoard KnightAttacks(Square KnightSquare);
    extern BitBoard PawnAttacks(Square PawnSquare, Side PawnSide);
    extern BitBoard RookAttacks(Square RookSquare, BitBoard AllPieces);
    extern BitBoard BishopAttacks(Square BishopSquare, BitBoard AllPieces);
    extern BitBoard QueenAttacks(Square QueenSquare, BitBoard AllPieces);

    extern BitBoard GetAllAttacks(Side s, Board Position);

    extern BitBoard IsInCheck(Side s, Board Position);

    extern short GetSquareRank(Square s);

#endif