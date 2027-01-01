#include "pieces.h"
#include "board.h"
#include "movegen.h"
#include "misc.h"
#include "evaluate.h"

move Search(Board Position, Side s, int depth) {

    moveNode legalMoves = GetAllLegalMoves(Position, s);
    moveNode* movePtr = legalMoves.ptr;

    double eval = 0.0;
    move BestMove = legalMoves.m;

    while (movePtr != NULL) {

        move CandidateMove = movePtr->m;

        Board HypotheticalPosition = Position;

        ExecuteMove(CandidateMove, &HypotheticalPosition);
        double aftermath = 0.0;

        if (depth<=0) {aftermath = Evaluate(HypotheticalPosition);}
        else {aftermath = Search(Position, 1-s, depth-1);}

        if (aftermath > eval) {

            eval = aftermath;
            BestMove = CandidateMove;

        }

    }

    return BestMove;

}
