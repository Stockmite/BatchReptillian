#include <stdbool.h>

#include "pieces.h"
#include "board.h"

typedef short move;

typedef struct {

    Square Og;
    Square Dest;

    bool IsEnPassant;
    bool IsCastle;

} moveInfo;

move GenerateMove(moveInfo info) {



}