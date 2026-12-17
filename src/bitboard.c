#include <math.h>

typedef unsigned long long BitBoard;
typedef unsigned short int Square;

typedef enum {Pawn, Rook, Knight, Bishop, Queen, King} Piece;
typedef struct {
    BitBoard Kings;
    BitBoard Queens;
    BitBoard Knights;
    BitBoard Bishops;
    BitBoard Rooks;
    BitBoard Pawns;

    BitBoard White;
    BitBoard Black;

    unsigned char CastlingRights;
    BitBoard PreviousPawnPlacement;

} Board;

#define FileLength 8
#define RankLength 8
#define PossibleDiagonals 64
#define PossibleAntiDs 64

#define TotalNumberOfSquares 64

#define EmptyBoard 0ull
#define NoSquares 0ull

BitBoard Rank8 = 0xFF00000000000000ull;
BitBoard Rank1 = 0xFFull;

BitBoard hFile = 0x8080808080808080ull;
BitBoard aFile = 0x101010101010101ull;

BitBoard RankLookup[RankLength] = {
    255ull,
    65280ull,
    16711680ull,
    4278190080ull,
    1095216660480ull,
    280375465082880ull,
    71776119061217280ull,
    18374686479671623680ull
};

BitBoard FileLookup[FileLength] = {
    72340172838076673ull,
    144680345676153346ull,
    289360691352306692ull,
    578721382704613384ull,
    1157442765409226768ull,
    2314885530818453536ull,
    4629771061636907072ull,
    9259542123273814144ull
};

BitBoard DiagonalLookup[PossibleDiagonals] = {
 9241421688590303744ull,
36099303471055872ull,
141012904183808ull,
550831656960ull,
2151686144ull,
8404992ull,
32768ull,
0ull,
4620710844295151616ull,
9241421688590303233ull,
36099303471054850ull,
141012904181764ull,
550831652872ull,
2151677968ull,
8388640ull,
64ull,
2310355422147510272ull,
4620710844295020800ull,
9241421688590041601ull,
36099303470531586ull,
141012903135236ull,
550829559816ull,
2147491856ull,
16416ull,
1155177711056977920ull,
2310355422114021376ull,
4620710844228043008ull,
9241421688456086017ull,
36099303202620418ull,
141012367312900ull,
549757915144ull,
4202512ull,
577588851233521664ull,
1155177702483820544ull,
2310355404967706624ull,
4620710809935413504ull,
9241421619870827009ull,
36099166032102402ull,
140738026276868ull,
1075843080ull,
288793326105133056ull,
577586656505233408ull,
1155173313027244032ull,
2310346626054553600ull,
4620693252109107456ull,
9241386504218214913ull,
36028934726878210ull,
275415828484ull,
144115188075855872ull,
288231475663339520ull,
576462955621646336ull,
2305851822520205312ull,
4611703645040410880ull,
9223407290080821761ull,
70506452091906ull,
281474976710656ull,
564049465049088ull,
1128103225065472ull,
2256206466908160ull,
4512412933881856ull,
9024825867763968ull,
18049651735527937ull
};

BitBoard AntiDLookup[PossibleAntiDs] = {
 0ull,
256ull,
66048ull,
16909312ull,
4328785920ull,
1108169199616ull,
283691315109888ull,
72624976668147712ull,
2ull,
65540ull,
16908296ull,
4328783888ull,
1108169195552ull,
283691315101760ull,
72624976668131456ull,
145249953336262656ull,
516ull,
16778248ull,
4328523792ull,
1108168675360ull,
283691314061376ull,
72624976666050688ull,
145249953332101120ull,
290499906664136704ull,
132104ull,
4295231504ull,
1108102090784ull,
283691180892224ull,
72624976399712384ull,
145249952799424512ull,
290499905598783488ull,
580999811180789760ull,
33818640ull,
1099579265056ull,
283674135240768ull,
72624942308409472ull,
145249884616818688ull,
290499769233571840ull,
580999538450366464ull,
1161999072605765632ull,
8657571872ull,
281492291854400ull,
72620578621636736ull,
145241157243273216ull,
290482314486480896ull,
580964628956184576ull,
1161929253617401856ull,
2323857407723175936ull,
2216338399296ull,
72062026714726528ull,
144124053429452800ull,
288248106858840064ull,
576496213700902912ull,
1152992423106838528ull,
2305983746702049280ull,
4611686018427387904ull,
567382630219904ull,
1134765260439552ull,
2269530520813568ull,
4539061024849920ull,
9078117754732544ull,
18155135997837312ull,
36028797018963968ull,
0ull
};

#define N 8
#define S -8
#define E 1
#define W -1

#define NE 9
#define NW 7
#define SE -7
#define SW -9

short GetSquareFile(Square s) {return s % 8;}

BitBoard GetLSB(BitBoard BB) {

    return BB & -BB;

}

int GetPopCount(BitBoard BB) {

    int PopCount = 0;

    while (BB) {
        BB ^= GetLSB(BB);
        PopCount++;
    }

    return PopCount;

}

BitBoard SquareBB(Square s) {return 1ull << s;}

BitBoard IsValidDestination(Square Dest, Square Origin) {

    if ((Dest > 63) || (Dest < 0)) {return NoSquares;}

    return (abs(GetSquareFile(Dest)) - abs(GetSquareFile(Origin)) <= 2) ? SquareBB(Dest) : 0ull;

}

BitBoard SlidingPieceXRay(Square PieceSquare, Piece PieceType) {

    BitBoard XRay = NoSquares;

    short File = GetSquareFile(PieceSquare);
    short Rank = (PieceSquare-File)/8;

    switch (PieceType) {
        case Rook:
            XRay |= (FileLookup[File] | RankLookup[Rank]);
            break;
        case Bishop:
            XRay |= (DiagonalLookup[PieceSquare] | AntiDLookup[PieceSquare]);
            break;
        case Queen:
            XRay |= (FileLookup[File] | RankLookup[Rank]);
            XRay |= (DiagonalLookup[PieceSquare] | AntiDLookup[PieceSquare]);
            break;
    }

    return XRay ^ SquareBB(PieceSquare);

}

BitBoard AimAttack(Square location, BitBoard AllPieces, int Direction) {

    BitBoard SpecificAim = NoSquares;

    Square CurSquare = location+Direction;
    BitBoard ValidDest = IsValidDestination(CurSquare, location);

    while (ValidDest) {

        SpecificAim |= ValidDest;

        CurSquare += Direction;
        ValidDest = IsValidDestination(CurSquare, location);

        if (AllPieces & SquareBB(CurSquare)) {break;}

    }

    return SpecificAim;
}

BitBoard CalculateAim(Square location, BitBoard AllPieces, Piece PieceType) {

    BitBoard AimMask = NoSquares;

    //Shhh, you have NOT seen this anywhere else, shush
    int BishopDirections[4] = {NE, NW, SW, SE};
    int RookDirections[4] = {N, W, S, E};

    for (int DirIndex = 0; DirIndex < 4; DirIndex++) {

        int Direction = (PieceType == Rook) ? RookDirections[DirIndex] : BishopDirections[DirIndex];

        AimMask |= AimAttack(location, AllPieces, Direction);
    }

    return AimMask;

}

BitBoard GetOccupancyMask(Square location, BitBoard AllPieces, Piece PieceType) {

    BitBoard RelevantBits = NoSquares;

    switch (PieceType) {
        case Bishop:
            RelevantBits = CalculateAim(location, EmptyBoard, PieceType) & ~(aFile&hFile&Rank1&Rank8);
            break;
        case Rook:
            RelevantBits |= (AimAttack(location, EmptyBoard, N) & ~Rank8);
            RelevantBits |= (AimAttack(location, EmptyBoard, S) & ~Rank1);
            RelevantBits |= (AimAttack(location, EmptyBoard, W) & ~aFile);
            RelevantBits |= (AimAttack(location, EmptyBoard, E) & ~hFile);
            break;
    }

    return RelevantBits & AllPieces;

}