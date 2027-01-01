#include <stdbool.h>

typedef short move;

typedef struct {

    Square Og;
    Square Dest;

    Piece Promotion;

    bool SpecialMoveFlag;

} moveInfo;

extern moveInfo ExtractMoveInfo (move m);

extern void ExecuteMove(move m, Board* Position);

extern moveNode GetAllLegalMoves(Board Position, Side s);