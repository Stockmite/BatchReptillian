#include "pieces.h"
#include "board.h"

float PieceValues[PieceTypeCount] = {5.0f, 3.0f, 3.25f, 9.0f, 100000.0f, 1.0f, 0.0f};

double CalculateMaterial(Board Position, Side s) {

    float material = 0.0f;

    BitBoard AllPieces = GetAllPieces(Position);

    while (AllPieces) {

        BitBoard PieceSpot = GetLSB(AllPieces);

        Square s = log2(PieceSpot);

        material += PieceValues[Position.PiecePerSquare[s]];

        AllPieces ^= PieceSpot;

    }

    return material;

}

double Evaluate(Board Position) {

    float Material = CalculateMaterial(Position, White) - CalculateMaterial(Position, Black);

    return Material;

}