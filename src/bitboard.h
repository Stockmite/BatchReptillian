typedef unsigned long long BitBoard;
typedef unsigned short int Square;

#ifndef N

#define N 8
#define S -8
#define E 1
#define W -1

#define NE 9
#define NW 7
#define SE -7
#define SW -9

#define TotalNumberOfSquares 64

#define FileLength 8
#define RankLength 8
#define PossibleDiagonals 64
#define PossibleAntiDs 64

#endif

extern BitBoard RankLookup[RankLength];
extern BitBoard FileLookup[RankLength];

extern BitBoard DiagonalLookup[TotalNumberOfSquares];
extern BitBoard AntiDLookup[TotalNumberOfSquares];

extern BitBoard SquareBB(Square s);

extern BitBoard IsValidDestination(Square Dest, Square Origin);

extern GetPieceSide(Square PieceSquare);

extern GetSquareFile(Square s);