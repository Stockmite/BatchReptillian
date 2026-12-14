typedef unsigned long long BitBoard;
typedef unsigned short int Square;

#define N 8
#define S -8
#define E 1
#define W -1

#define NE 9
#define NW 7
#define SE -7
#define SW -9

extern BitBoard SquareBB(Square s);

extern BitBoard IsValidDestination(Square Dest, Square Origin);