#include "bitboard.h"

#ifndef SideCount

    #define SideCount 2
    #define PieceTypeCount 7
    typedef struct {

        Piece PiecePerSquare[SquareTotal];
        BitBoard PieceBitBoards[PieceTypeCount];

        BitBoard Sides[SideCount];

        Side SideToMove;

        int HalfMoveClock;

        short CastlingRights;
    
        short UnmovedPawns;
        BitBoard PreviousPawnPlacement;

    } Board;
#endif

typedef struct {
    Piece PieceType;
    Square s;
} PieceInfo;

#ifndef MagicsData
    typedef struct {

        LLU Magics[SquareTotal];
        LLU* KeyMask[SquareTotal];

    } MagicsData;
#endif

#define GetAllPiecesF 0x0ull

extern void GenerateMagics(LLU MagicsBuff[SquareTotal], Piece PieceType);
extern void GetMasksPerKeys(LLU* KeyToMaskMap[SquareTotal], LLU MagicsBuff[SquareTotal], Piece PieceType);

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

short GetSquareRank(Square s) {return (s-GetSquareFile(s))/8;}

#ifndef GetAllPiecesF
    BitBoard GetAllPieces(Board Position) {return Position.Sides[White] | Position.Sides[Black];}
#endif