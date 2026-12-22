#include <stdio.h>
#include <stdbool.h>

#include "test.h"
#include "../src/pieces.h"
#include "../src/board.h"

int main() {

    //We will begin with the easier attacks: King and Knight

    BitBoard MaskNo4Ranks[RankCount] = {0xFE, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1};
    BitBoard MaskNo4 = CreateMaskPerRank(MaskNo4Ranks);

    MagicsData MagicsInfo;
    GenerateMagics(MagicsInfo.Magics, Rook);
    GetMasksPerKeys(MagicsInfo.KeyMask, MagicsInfo.Magics, Rook);

    BitBoard AllegedRookMask = RookAttacks(a1, EmptyBoard, MagicsInfo);

    AssertEquals(AllegedRookMask, MaskNo4);

    ViewMask(MaskNo4);
    ViewMask(AllegedRookMask);

}