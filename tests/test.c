#include <stdio.h>
#include <stdbool.h>

#include "test.h"
#include "../src/pieces.h"
#include "../src/board.h"

int main() {

    //We will begin with the easier attacks: King and Knight

    BitBoard MaskNo1Ranks[RankCount] = {0xA, 0x11, 0x0, 0x11, 0xA, 0x0, 0x0, 0x0};
    BitBoard MaskNo1 = CreateMaskPerRank(MaskNo1Ranks);

    BitBoard AllegedKnightMask = KnightAttacks(c3);

    AssertEquals(AllegedKnightMask, MaskNo1);

    ViewMask(MaskNo1);
    ViewMask(AllegedKnightMask);
}