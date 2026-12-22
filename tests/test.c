#include <stdio.h>
#include <stdbool.h>

#include "test.h"
#include "../src/pieces.h"
#include "../src/board.h"

int main() {

    //We will begin with the easier attacks: King and Knight

    BitBoard MaskNo3Ranks[RankCount] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x28, 0x0, 0x0};
    BitBoard MaskNo3 = CreateMaskPerRank(MaskNo3Ranks);

    BitBoard AllegedPawnMask = PawnAttacks(e7, Black);

    AssertEquals(AllegedPawnMask, MaskNo3);

    ViewMask(MaskNo3);
    ViewMask(AllegedPawnMask);
}