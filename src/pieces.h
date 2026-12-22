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

#ifndef Side
    typedef enum {Black,White} Side;
#endif

#ifndef Piece
    typedef enum {Pawn, Rook, Knight, Bishop, Queen, King} Piece;
#endif

#ifndef MagicsData
    typedef struct {

        LLU Magics[SquareTotal];
        LLU* KeyMask[SquareTotal];

    } MagicsData;
#endif

extern BitBoard KingAttacks(Square KingSquare);
extern BitBoard KnightAttacks(Square KnightSquare);
extern BitBoard PawnAttacks(Square PawnSquare, Side PawnSide);
extern BitBoard RookAttacks(Square RookSquare, BitBoard AllPieces, MagicsData RMagicsData);
extern BitBoard BishopAttacks(Square BishopSquare, BitBoard AllPieces, MagicsData BMagicsData);
extern BitBoard QueenAttacks(Square QueenSquare, BitBoard AllPieces, MagicsData RMagicsData, MagicsData BMagicsData);