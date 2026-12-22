#include <stdio.h>
#include <stdbool.h>

#include "test.h"
#include "../src/pieces.h"
#include "../src/board.h"

int main() {

    //We will begin with the easier attacks: King and Knight

    BitBoard MaskNo2Ranks[RankCount] = {0x28, 0x38, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
    BitBoard MaskNo2 = CreateMaskPerRank(MaskNo2Ranks);

    BitBoard AllegedKingMask = KingAttacks(e1);

    AssertEquals(AllegedKingMask, MaskNo2);

    ViewMask(MaskNo2);
    ViewMask(AllegedKingMask);
}