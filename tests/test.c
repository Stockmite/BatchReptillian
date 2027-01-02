#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "test.h"
#include "../src/pieces.h"
#include "../src/board.h"
#include "../src/misc.h"
#include "../src/movegen.h"

int main() {

    for (Square s = 0; s < SquareTotal; s++) {

        PieceInfo info; info.PieceType = Rook; info.s = s;

        LLU Magic = GetMagicForSquare(info);

        printf("%llullu\n", Magic);

    }

}