#include "bitboard.h"

#ifndef Board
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
    
    int UnmovedPawns;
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

extern void GenerateMagics(LLU MagicsBuff[SquareTotal], Piece PieceType);
extern void GetMasksPerKeys(LLU* KeyToMaskMap[SquareTotal], LLU MagicsBuff[SquareTotal], Piece PieceType);

extern BitBoard GetOccupancyMaskFromIndex(int index, BitBoard BaseMask);
extern BitBoard GetOccupancyMask(Square location, BitBoard AllPieces, Piece PieceType);
extern BitBoard CalculateAim(Square location, BitBoard AllPieces, Piece PieceType);

extern LLU GetMagicForSquare(PieceInfo info);
extern LLU* GetKeyPairForSquare(PieceInfo info, LLU MagicNumber);

extern BitBoard RayAttack(Square location, BitBoard AllPieces, int Direction);

extern BitBoard KingAttacks(Square KingSquare);
extern BitBoard KnightAttacks(Square KnightSquare);
extern BitBoard PawnAttacks(Square PawnSquare, Side PawnSide);
extern BitBoard RookAttacks(Square RookSquare, BitBoard AllPieces, MagicsData RMagicsData);
extern BitBoard BishopAttacks(Square BishopSquare, BitBoard AllPieces, MagicsData BMagicsData);
extern BitBoard QueenAttacks(Square QueenSquare, BitBoard AllPieces, MagicsData RMagicsData, MagicsData BMagicsData);