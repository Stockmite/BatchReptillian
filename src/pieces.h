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
