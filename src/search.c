#include <stdlib.h>

#include "pieces.h"
#include "board.h"
#include "movegen.h"
#include "misc.h"
#include "evaluate.h"

#define PositiveInf (100000000.0)
#define NegativeInf -(100000000.0)

typedef struct {

    move m;
    double eval;

} EvalPerMove;

float Minimax(Board Position, Side s, int depth, int alpha, int beta, moveNode legalMoves) {

    moveNode* movePtr = legalMoves.ptr;

    double eval = 0.0;

    while (movePtr != NULL) {

        move CandidateMove = movePtr->m;

        Board HypotheticalPosition = Position;

        ExecuteMove(CandidateMove, &HypotheticalPosition);
        double aftermath = 0.0;

        if (depth<=0) {aftermath = Evaluate(HypotheticalPosition);}
        else {aftermath = Search(Position, 1-s, depth-1, alpha, beta);}

        switch (s) {
            case White:
                eval = max(aftermath, eval);
                alpha = max(alpha, eval);
                break;
            case Black:
                eval = min(aftermath, eval);
                beta = min(beta, eval);
                break;
        }

        if (beta <= alpha) {break;}

    }

    return eval;

}

move Search(Board Position, Side s, int depth) {

    moveNode legalMoves = GetAllLegalMoves(Position, s);
    moveNode* movePtr = legalMoves.ptr;

    EvalPerMove BestMove; BestMove.eval = 0.0; BestMove.m = 0;

    EvalPerMove* MoveEvalList = (EvalPerMove*)malloc((sizeof(EvalPerMove)*GetNodeCount(legalMoves)));

    for (int ind = 0; movePtr != NULL; ind++) {

        move CandidateMove = movePtr->m;

        Board HypotheticalPosition = Position;

        ExecuteMove(CandidateMove, &HypotheticalPosition);

        moveNode NewMoves = GetAllLegalMoves(Position, s);
        
        MoveEvalList[ind].eval = Minimax(Position, s, depth-1, NegativeInf, PositiveInf, NewMoves);
        MoveEvalList[ind].m = movePtr->m;

        switch (s) {
            case White:
                if (MoveEvalList[ind].eval > BestMove.eval) {BestMove = MoveEvalList[ind];}
                break;
            case Black:
                if (MoveEvalList[ind].eval < BestMove.eval) {BestMove = MoveEvalList[ind];}
                break;
        }

    }

    return BestMove.m;

}
