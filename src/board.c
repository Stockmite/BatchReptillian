#include <stdio.h>
#include <stdlib.h>

#include <ctype.h>

#ifndef PIECES
    #include "pieces.h"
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