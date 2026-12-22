#include <stdio.h>

#ifndef BitBoard
    typedef unsigned long long BitBoard;
#endif

#ifndef SquareTotal
    #define SquareTotal 64
#endif

#ifndef FileLength
    #define FileLength 8
    #define RankLength 8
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

BitBoard CreateMaskPerRank(BitBoard Ranks[RankLength]) {

    BitBoard Mask = NoSquares;

    for (int r = 0; r < RankLength; r++) {Mask |= (RankLength << (RankLength*r));}

    return Mask;

}