#include <stdio.h>
#include <stdlib.h>

#include <ctype.h>

#ifndef BitBoard
    typedef unsigned long long BitBoard;
#endif

#ifndef SquareTotal
    #define SquareTotal 64
#endif

#ifndef FileCount
    #define FileCount 8
    #define RankCount 8
#endif

#ifndef EmptyBoard
    #define EmptyBoard 0ull
    #define NoSquares 0ull
#endif

void ViewMask(BitBoard Mask) {

    printf("\n");

    for (int shift = 56; shift > -1; shift++) {

        //One year later and I still write the most delicious spaghetti code
        //Known to nerds all around the world :3

        BitBoard shiftedMask = Mask >> shift;

        if (shiftedMask & 1) {printf("1 ");}
        else {printf("0 ");}

        int square = shift+1;
        if ((square % 8 == 0)) {
            printf("\n");
            shift -= 16;
        }

    }

}

BitBoard CreateMaskPerRank(BitBoard Ranks[RankCount]) {

    BitBoard Mask = NoSquares;

    for (int r = 0; r < RankCount; r++) {Mask |= (Ranks[r] << (FileCount*r));}

    return Mask;

}

void CreatePiece(Square location, Board* Position, Side s, Piece PieceType) {

    BitBoard locationBB = SquareBB(location);

    Position->PiecePerSquare[location] = PieceType;
    Position->PieceBitBoards[PieceType] |= locationBB;
    Position->Sides[s] |= locationBB;

}

void DestroyPiece(Square location, Board* Position, Side s) {

    BitBoard locationBB = SquareBB(location);
    Piece PieceType = Position->PiecePerSquare[location];

    Position->PiecePerSquare[location] = Citizen;
    Position->PieceBitBoards[PieceType] &= ~locationBB;
    Position->Sides[s] &= ~locationBB;

}

#define a1 0
#define b1 1
#define c1 2
#define d1 3
#define e1 4
#define f1 5
#define g1 6
#define h1 7
#define a2 8
#define b2 9
#define c2 10
#define d2 11
#define e2 12
#define f2 13
#define g2 14
#define h2 15
#define a3 16
#define b3 17
#define c3 18
#define d3 19
#define e3 20
#define f3 21
#define g3 22
#define h3 23
#define a4 24
#define b4 25
#define c4 26
#define d4 27
#define e4 28
#define f4 29
#define g4 30
#define h4 31
#define a5 32
#define b5 33
#define c5 34
#define d5 35
#define e5 36
#define f5 37
#define g5 38
#define h5 39
#define a6 40
#define b6 41
#define c6 42
#define d6 43
#define e6 44
#define f6 45
#define g6 46
#define h6 47
#define a7 48
#define b7 49
#define c7 50
#define d7 51
#define e7 52
#define f7 53
#define g7 54
#define h7 55
#define a8 56
#define b8 57
#define c8 58
#define d8 59
#define e8 60
#define f8 61
#define g8 62
#define h8 63

#ifndef Rank8

#define Rank8 0xFF00000000000000ull
#define Rank1 0xFFull

#define hFile 0x8080808080808080ull
#define aFile 0x101010101010101ull

#endif

#define Rank6 0xFF0000000000ull
#define Rank3 0xFF0000ull

#define Rank7 0xFF000000000000ull
#define Rank2 0xFF00ull

void GetPieceFromChar(Board* pPosition, char letter, Square location) {

    switch (letter) {
        case 'Q':
            CreatePiece(location, pPosition, White, Queen);
            break;
        case 'q':
            CreatePiece(location, pPosition, Black, Queen);
            break;
        case 'K':
            CreatePiece(location, pPosition, White, King);
            break;
        case 'k':
            CreatePiece(location, pPosition, Black, King);
            break;
        case 'N':
            CreatePiece(location, pPosition, White, Knight);
            break;
        case 'n':
            CreatePiece(location, pPosition, Black, Knight);
            break;
        case 'P':
            CreatePiece(location, pPosition, White, Pawn);
            break;
        case 'p':
            CreatePiece(location, pPosition, Black, Pawn);
            break;
        case 'B':
            CreatePiece(location, pPosition, White, Bishop);
            break;
        case 'b':
            CreatePiece(location, pPosition, Black, Bishop);
            break;
        case 'R':
            CreatePiece(location, pPosition, White, Rook);
            break;
        case 'r':
            CreatePiece(location, pPosition, Black, Rook);
            break;

    }

}

Board InitializePosition() {

    Board NewPosition;

    for (Square location = 0; location < SquareTotal; location++) {

        NewPosition.PiecePerSquare[location] = Citizen;

    }

    NewPosition.CastlingRights = 0x3F;
    NewPosition.HalfMoveClock = 0;
    NewPosition.SideToMove = White;
    NewPosition.UnmovedPawns = 0xFFFF;

    return NewPosition;

}

Board read_FEN_string(char* FenString) {

    //Yes, this code is completely unprepared to handle invalid FEN strings, oh well

        Board NewPosition = InitializePosition();

        Square location = 63;

        int index; 

        for (index = 0; (FenString[index] != '\0') && (location > -1); index++) {

            char buf = FenString[index];

            if (isalpha(buf) && (buf != '/')) {

                GetPieceFromChar(&NewPosition, buf, location);
                location--;

            } else if (isdigit(buf)) {

                Square EmptyDistance = (Square)(buf - '0');
                location -= EmptyDistance;
            }

        }

        int spaceCount = 0;

        for (index = index; (FenString[index] != '\0'); index++) {

            if (FenString[index] == ' ') {spaceCount++; continue;}

            switch (spaceCount) {
                case 1:
                    break;

            }

        }

        return NewPosition;

}