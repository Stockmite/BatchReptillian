#include <stdio.h>

#ifndef BitBoard
    typedef unsigned long long BitBoard;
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

BitBoard CreateMaskPerRank(BitBoard Ranks[8]) {

    

}