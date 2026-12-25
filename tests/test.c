#include <stdio.h>
#include <stdbool.h>

#include "test.h"
#include "../src/pieces.h"
#include "../src/board.h"

int main() {

    BitBoard MaskNo4Ranks[RankCount] = {0x2, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1};
    BitBoard MaskNo4 = CreateMaskPerRank(MaskNo4Ranks);

    MagicsData MagicsInfo;
    for (Square s = 0; s < h8+1; s++) {
        printf("%d\n", s);

        PieceInfo info; info.PieceType = Bishop; info.s = s;

        MagicsInfo.Magics[s] = GetMagicForSquare(info);
        //MagicsInfo.KeyMask[s] = GetKeyPairForSquare(info, MagicsInfo.Magics[s]);

    }

    //BitBoard AllegedRookMask = RookAttacks(a1, 0x2, MagicsInfo);

    //AssertEquals(AllegedRookMask, MaskNo4);

    //ViewMask(MaskNo4);
    //ViewMask(AllegedRookMask);

}