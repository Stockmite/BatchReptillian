#include <stdbool.h>

#include "pieces.h"
#include "board.h"

typedef short move;

typedef struct {

    Square Og;
    Square Dest;

} moveInfo;

move GenerateMove(moveInfo info) {

    move NewMove = 0;

    NewMove |= (info.Og << 10);
    NewMove |= (info.Dest << 5);

    return NewMove;

}