#ifndef BITBOARD

    #define BITBOARD

    typedef unsigned long long BitBoard;
    typedef unsigned short int Square;
    typedef unsigned long long LLU;

    typedef enum {Black,White} Side;
    typedef enum {Rook, Knight, Bishop, Queen, King, Pawn, Citizen} Piece;

    #define N 8
    #define S -8
    #define E 1
    #define W -1

    #define NE 9
    #define NW 7
    #define SE -7
    #define SW -9

    #define SquareTotal 64

    #define FileCount 8
    #define RankCount 8
    #define PossibleDiagonals 64
    #define PossibleAntiDs 64

    #define EmptyBoard 0ull
    #define NoSquares 0ull

    #define PieceTypeCount 7
    #define SideCount 2

    typedef struct {
        Piece PiecePerSquare[SquareTotal];

        BitBoard PieceBitBoards[PieceTypeCount];

        BitBoard Sides[SideCount];

        int SideToMove;

        int HalfMoveClock;

        unsigned char CastlingRights;

        short UnmovedPawns;
        short EnPassantSquares;

    } Board;

    extern LLU RMagicNumbers[SquareTotal];
    extern LLU RKeyMaskMap[SquareTotal][4096];

    extern LLU BMagicNumbers[SquareTotal];
    extern LLU BKeyMaskMap[SquareTotal][4096];

    extern BitBoard GetLSB(BitBoard BB);

    extern BitBoard RankLookup[RankCount];
    extern BitBoard FileLookup[FileCount];

    extern BitBoard DiagonalLookup[SquareTotal];
    extern BitBoard AntiDLookup[SquareTotal];

    extern int RookShifts[SquareTotal];
    extern int BishopShifts[SquareTotal];

    extern int GetPopCount(BitBoard BB);
    extern BitBoard SquareBB(Square s);

    extern BitBoard IsValidDestination(Square Dest, Square Origin);

    extern short GetSquareFile(Square s);

    extern BitBoard GetOccupancyMask(Square location, BitBoard AllPieces, Piece PieceType);

    extern BitBoard CalculateAim(Square location, BitBoard AllPieces, Piece PieceType);

    extern BitBoard TraceRay(Square s1, Square s2);

    extern BitBoard GetAllPieces(Board Position);

    extern BitBoard RBaseMasks[SquareTotal];
    extern BitBoard BBaseMasks[SquareTotal];

#endif