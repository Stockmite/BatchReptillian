#include <stdlib.h>
#include <stdbool.h>

#include <math.h>

typedef unsigned long long BitBoard;
typedef BitBoard* BBlist;
typedef unsigned long long LLU;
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

typedef struct {
    Piece PieceType;
    Square s;
} PieceInfo;

#define FileCount 8
#define RankCount 8
#define PossibleDiagonals 64
#define PossibleAntiDs 64

#define SquareTotal 64

#define EmptyBoard 0ull
#define NoSquares 0ull

BitBoard Rank8 = 0xFF00000000000000ull;
BitBoard Rank1 = 0xFFull;

BitBoard hFile = 0x8080808080808080ull;
BitBoard aFile = 0x101010101010101ull;

BitBoard RankLookup[RankCount] = {
    255ull,
    65280ull,
    16711680ull,
    4278190080ull,
    1095216660480ull,
    280375465082880ull,
    71776119061217280ull,
    18374686479671623680ull
};

BitBoard FileLookup[FileCount] = {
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
 9241421688590303744llu,
36099303471055872llu,
141012904183808llu,
550831656960llu,
2151686144llu,
8404992llu,
32768llu,
0llu,
4620710844295151616llu,
9241421688590303233llu,
36099303471054850llu,
141012904181764llu,
550831652872llu,
2151677968llu,
8388640llu,
64llu,
2310355422147510272llu,
4620710844295020800llu,
9241421688590041601llu,
36099303470531586llu,
141012903135236llu,
550829559816llu,
2147491856llu,
16416llu,
1155177711056977920llu,
2310355422114021376llu,
4620710844228043008llu,
9241421688456086017llu,
36099303202620418llu,
141012367312900llu,
549757915144llu,
4202512llu,
577588851233521664llu,
1155177702483820544llu,
2310355404967706624llu,
4620710809935413504llu,
9241421619870827009llu,
36099166032102402llu,
140738026276868llu,
1075843080llu,
288793326105133056llu,
577586656505233408llu,
1155173313027244032llu,
2310346626054553600llu,
4620693252109107456llu,
9241386504218214913llu,
36028934726878210llu,
275415828484llu,
144115188075855872llu,
288231475663339520llu,
576462955621646336llu,
1152925911260069888llu,
2305851822520205312llu,
4611703645040410880llu,
9223407290080821761llu,
70506452091906llu,
0llu,
281474976710656llu,
564049465049088llu,
1128103225065472llu,
2256206466908160llu,
4512412933881856llu,
9024825867763968llu,
18049651735527937llu
};

BitBoard AntiDLookup[PossibleAntiDs] = {
0llu,
256llu,
66048llu,
16909312llu,
4328785920llu,
1108169199616llu,
283691315109888llu,
72624976668147712llu,
2llu,
65540llu,
16908296llu,
4328783888llu,
1108169195552llu,
283691315101760llu,
72624976668131456llu,
145249953336262656llu,
516llu,
16778248llu,
4328523792llu,
1108168675360llu,
283691314061376llu,
72624976666050688llu,
145249953332101120llu,
290499906664136704llu,
132104llu,
4295231504llu,
1108102090784llu,
283691180892224llu,
72624976399712384llu,
145249952799424512llu,
290499905598783488llu,
580999811180789760llu,
33818640llu,
1099579265056llu,
283674135240768llu,
72624942308409472llu,
145249884616818688llu,
290499769233571840llu,
580999538450366464llu,
1161999072605765632llu,
8657571872llu,
281492291854400llu,
72620578621636736llu,
145241157243273216llu,
290482314486480896llu,
580964628956184576llu,
1161929253617401856llu,
2323857407723175936llu,
2216338399296llu,
72062026714726528llu,
144124053429452800llu,
288248106858840064llu,
576496213700902912llu,
1152992423106838528llu,
2305983746702049280llu,
4611686018427387904llu,
567382630219904llu,
1134765260439552llu,
2269530520813568llu,
4539061024849920llu,
9078117754732544llu,
18155135997837312llu,
36028797018963968llu,
0llu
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

int RookBlockerCardinality[SquareTotal] = {4096,
2048,
2048,
2048,
2048,
2048,
2048,
4096,
2048,
1024,
1024,
1024,
1024,
1024,
1024,
2048,
2048,
1024,
1024,
1024,
1024,
1024,
1024,
2048,
2048,
1024,
1024,
1024,
1024,
1024,
1024,
2048,
2048,
1024,
1024,
1024,
1024,
1024,
1024,
2048,
2048,
1024,
1024,
1024,
1024,
1024,
1024,
2048,
2048,
1024,
1024,
1024,
1024,
1024,
1024,
2048,
4096,
2048,
2048,
2048,
2048,
2048,
2048,
4096};
int RookAttackCardinality[SquareTotal] = {49,
42,
70,
84,
84,
70,
42,
49,
42,
36,
60,
72,
72,
60,
36,
42,
70,
60,
100,
120,
120,
100,
60,
70,
84,
72,
120,
144,
144,
120,
72,
84,
84,
72,
120,
144,
144,
120,
72,
84,
70,
60,
100,
120,
120,
100,
60,
70,
42,
36,
60,
72,
72,
60,
36,
42,
49,
42,
70,
84,
84,
70,
42,
49};
int RookShifts[SquareTotal] = {12,
11,
11,
11,
11,
11,
11,
12,
11,
10,
10,
10,
10,
10,
10,
11,
11,
10,
10,
10,
10,
10,
10,
11,
11,
10,
10,
10,
10,
10,
10,
11,
11,
10,
10,
10,
10,
10,
10,
11,
11,
10,
10,
10,
10,
10,
10,
11,
11,
10,
10,
10,
10,
10,
10,
11,
12,
11,
11,
11,
11,
11,
11,
12};
BitBoard RBaseMasks[SquareTotal] = {282578800148990llu,
565157600297725llu,
1130315200595195llu,
2260630401190135llu,
4521260802380015llu,
9042521604759775llu,
18085043209519295llu,
36170086419038335llu,
282578800213504llu,
565157600361728llu,
1130315200658176llu,
2260630401251072llu,
4521260802436864llu,
9042521604808448llu,
18085043209551616llu,
36170086419037952llu,
282578816729344llu,
565157616747008llu,
1130315216782336llu,
2260630416852992llu,
4521260816994304llu,
9042521617276928llu,
18085043217842176llu,
36170086418972672llu,
282583044784384llu,
565161811378688llu,
1130319344567296llu,
2260634410944512llu,
4521264543698944llu,
9042524809207808llu,
18085045340225536llu,
36170086402260992llu,
283665426874624llu,
566235637088768llu,
1131376057517056llu,
2261656898373632llu,
4522218580086784llu,
9043341943513088llu,
18085588670365696llu,
36170082124070912llu,
560755241976064llu,
841135018869248llu,
1401894572655616llu,
2523413680228352llu,
4766451895373824llu,
9252528325664768llu,
18224681186246656llu,
36168986907410432llu,
71495747907944704llu,
71215376754672128llu,
70654634448126976llu,
69533149835036672llu,
67290180608856064llu,
62804242156494848llu,
53832365251772416llu,
35888611442327552llu,
18302911464433844480llu,
18231136449196065280llu,
18087586418720506880llu,
17800486357769390080llu,
17226286235867156480llu,
16077885992062689280llu,
13781085504453754880llu,
9187484529235886080llu};

//(The "Shifts" are actually the pop count of base masks)

int BishopBlockerCardinality[SquareTotal] = {128,
128,
128,
128,
128,
128,
128,
128,
128,
512,
512,
512,
512,
512,
512,
128,
128,
512,
2048,
2048,
2048,
2048,
512,
128,
128,
512,
2048,
8192,
8192,
2048,
512,
128,
128,
512,
2048,
8192,
8192,
2048,
512,
128,
128,
512,
2048,
2048,
2048,
2048,
512,
128,
128,
512,
512,
512,
512,
512,
512,
128,
128,
128,
128,
128,
128,
128,
128,
128};
int BishopAttackCardinality[SquareTotal] = {7,
6,
10,
12,
12,
10,
6,
7,
6,
6,
10,
12,
12,
10,
6,
6,
10,
10,
40,
48,
48,
40,
10,
10,
12,
12,
48,
108,
108,
48,
12,
12,
12,
12,
48,
108,
108,
48,
12,
12,
10,
10,
40,
48,
48,
40,
10,
10,
6,
6,
10,
12,
12,
10,
6,
6,
7,
6,
10,
12,
12,
10,
6,
7};
int BishopShifts[SquareTotal] = {6,
7,
7,
7,
7,
7,
7,
6,
7,
7,
9,
9,
9,
9,
7,
7,
7,
9,
9,
11,
11,
9,
9,
7,
7,
9,
11,
11,
11,
11,
9,
7,
7,
9,
11,
11,
11,
11,
9,
7,
7,
9,
9,
11,
11,
9,
9,
7,
7,
7,
9,
9,
9,
9,
7,
7,
6,
7,
7,
7,
7,
7,
7,
6};
BitBoard BBaseMasks[SquareTotal] = {18049651735527936llu,
70506452091904llu,
275415828992llu,
1075975168llu,
38021120llu,
8657588224llu,
2216338399232llu,
567382630219776llu,
9024825867763712llu,
18049651735527424llu,
70506452221952llu,
275449643008llu,
9733406720llu,
2216342585344llu,
567382630203392llu,
1134765260406784llu,
4512412933816832llu,
9024825867633664llu,
18049651768822272llu,
70515108615168llu,
2491752130560llu,
567383701868544llu,
1134765256220672llu,
2269530512441344llu,
2256206450263040llu,
4512412900526080llu,
9024834391117824llu,
18051867805491712llu,
637888545440768llu,
1135039602493440llu,
2269529440784384llu,
4539058881568768llu,
1128098963916800llu,
2256197927833600llu,
4514594912477184llu,
9592139778506752llu,
19184279556981248llu,
2339762086609920llu,
4538784537380864llu,
9077569074761728llu,
562958610993152llu,
1125917221986304llu,
2814792987328512llu,
5629586008178688llu,
11259172008099840llu,
22518341868716544llu,
9007336962655232llu,
18014673925310464llu,
2216338399232llu,
4432676798464llu,
11064376819712llu,
22137335185408llu,
44272556441600llu,
87995357200384llu,
35253226045952llu,
70506452091904llu,
567382630219776llu,
1134765260406784llu,
2832480465846272llu,
5667157807464448llu,
11333774449049600llu,
22526811443298304llu,
9024825867763712llu,
18049651735527936llu};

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

    return (abs((GetSquareFile(Dest)) - GetSquareFile(Origin)) <= 2) ? SquareBB(Dest) : NoSquares;

}

LLU RandomLLU() {

    //I did NOT copy this from a website, that is SLANDER >:(
    LLU N1, N2, N3, N4;
    N1 = (LLU)(rand()) & 0xFFFF; N2 = (LLU)(rand()) & 0xFFFF;
    N3 = (LLU)(rand()) & 0xFFFF; N4 = (LLU)(rand()) & 0xFFFF;
    return N1 | (N2 << 16) | (N3 << 32) | (N4 << 48);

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

        if (AllPieces & SquareBB(CurSquare)) {break;}

        CurSquare += Direction;
        ValidDest = IsValidDestination(CurSquare, CurSquare-Direction);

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
            RelevantBits = CalculateAim(location, EmptyBoard, PieceType) & ~(aFile|hFile|Rank1|Rank8);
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

int IndexOccupancyMask(BitBoard OccupancyMask, BitBoard BaseMask) {

    int index = 0;

    for (int shift = 0; BaseMask; shift++) {

        BitBoard CurLSB = GetLSB(BaseMask);
        if (CurLSB&OccupancyMask) {index |= (1 << shift);}

        BaseMask ^= CurLSB;

    }

    return index;

}

BitBoard GetOccupancyMaskFromIndex(int index, BitBoard BaseMask) {

    BitBoard OccupancyMask = NoSquares;

    for (int shift = 0; BaseMask; shift++) {

        BitBoard CurLSB = GetLSB(BaseMask);
        if ((index >> shift)&1) {OccupancyMask |= CurLSB;}

        BaseMask ^= CurLSB;

    }
    
    return OccupancyMask;

}

void GetBlockerAndAttackMasks(BBlist* BlockerMasks, BBlist* AttackMasks, PieceInfo info) {

    Piece PieceType = info.PieceType; Square s = info.s;
    
    BitBoard BaseMask = (PieceType==Rook) ? RBaseMasks[s] : BBaseMasks[s];
    int MaxBlockCount = 1 << GetPopCount(BaseMask); //All in the name of legibility

    BitBoard* BlockerBuff = (BitBoard*)malloc(sizeof(BitBoard)*MaxBlockCount);
    BitBoard* AttackBuff = (BitBoard*)malloc(sizeof(BitBoard)*MaxBlockCount);

    for (int blockind = 0; blockind < MaxBlockCount; blockind++) {

        BlockerBuff[blockind] = GetOccupancyMaskFromIndex(blockind, BaseMask);
        AttackBuff[blockind] = CalculateAim(s, BlockerBuff[blockind], PieceType);

    }

    *BlockerMasks = BlockerBuff; BlockerBuff = NULL;
    *AttackMasks = AttackBuff; AttackBuff = NULL;

}

bool IsMagic(LLU num, BitBoard* BlockerMasks, BitBoard* AttackPerBlock, PieceInfo info) {

    Square s = info.s;
    Piece PieceType = info.PieceType;

    int MaxBlockCount = (PieceType == Rook) ? RookBlockerCardinality[s] : BishopBlockerCardinality[s];
    int Shift = (PieceType == Rook) ? RookShifts[s] : BishopShifts[s];

    LLU * KeyToMaskMap = (LLU*)malloc(sizeof(LLU)*(MaxBlockCount));
    for (int i = 0; i < MaxBlockCount; i++) {KeyToMaskMap[i] = NoSquares;}

    for (int blockind = 0; blockind < MaxBlockCount; blockind++) {

        int AllegedKey = (int)((num * BlockerMasks[blockind]) >> (64-Shift));

        if (KeyToMaskMap[AllegedKey] == NoSquares) 
        {KeyToMaskMap[AllegedKey] = AttackPerBlock[blockind];}

        else if (KeyToMaskMap[AllegedKey] != AttackPerBlock[blockind]) {
            free(KeyToMaskMap);
            KeyToMaskMap = NULL;

            return false;

        }

    }

    free(KeyToMaskMap);
    KeyToMaskMap = NULL;

    return true;

}

LLU GetMagicForSquare(PieceInfo info) {

    Piece PieceType = info.PieceType = PieceType; Square s = info.s;
    BitBoard * BlockerMasks;
    BitBoard * AttackPerBlock;

    GetBlockerAndAttackMasks(&BlockerMasks, &AttackPerBlock, info);

    LLU PotentialNumber = 0;
    bool HasNumberBeenFound = false;

    int Shift = (PieceType == Rook) ? RookShifts[s] : BishopShifts[s];
    BitBoard BaseMask = (PieceType==Rook) ? RBaseMasks[s] : BBaseMasks[s];

    LLU minimumLSB = GetLSB(BaseMask);

    while (!HasNumberBeenFound) {

            //We want a massive number with a low pop count, so we do this lol
        PotentialNumber = RandomLLU() & RandomLLU() & RandomLLU();

            //We also wanna make sure the only time our magic product equals 0 is
            //when the blockermask is 0. So we do this check
        if (!((PotentialNumber * minimumLSB) >> (64-Shift))) {continue;}

        HasNumberBeenFound = IsMagic(PotentialNumber, BlockerMasks, AttackPerBlock, info);
    }


    free(BlockerMasks);
    BlockerMasks = NULL;
        
    free(AttackPerBlock);
    AttackPerBlock = NULL;

    return PotentialNumber;

}

void GenerateMagics(LLU MagicsBuff[SquareTotal], Piece PieceType) {

    for (Square s = 0; s < SquareTotal; s++) {

        PieceInfo info; info.PieceType = PieceType; info.s = s;
        
        LLU MagicNumber = GetMagicForSquare(info);
        MagicsBuff[s] = MagicNumber;

    }

}

LLU* GetKeyPairForSquare(PieceInfo info, LLU MagicNumber) {

    Piece PieceType = info.PieceType = PieceType; Square s = info.s;

    int Shift = (PieceType == Rook) ? RookShifts[s] : BishopShifts[s];
    int MaxBlockCount = (1 << Shift);
        
    LLU* KeyMapOnSquare = (LLU*)malloc(sizeof(LLU)*(MaxBlockCount));
    for (int i = 0; i < MaxBlockCount; i++) {KeyMapOnSquare[i] = NoSquares;}

    BitBoard BaseMask = (PieceType==Rook) ? RBaseMasks[s] : BBaseMasks[s];

    for (int blockind = 0; blockind < (MaxBlockCount); blockind++) {

        BitBoard OccupancyMask = GetOccupancyMaskFromIndex(blockind, BaseMask);
        BitBoard AttackMask = CalculateAim(s, OccupancyMask, PieceType);

        int key = (MagicNumber * OccupancyMask) >> (64-Shift);
        KeyMapOnSquare[key] = AttackMask;

    }

    return KeyMapOnSquare;
}

void GetMasksPerKeys(LLU* KeyToMaskMap[SquareTotal], LLU MagicsBuff[SquareTotal], Piece PieceType) {

    //Clearly more inefficient than building this functionality directly into the GenerateMagics
    //Func. Oh well, it's more pleasing for the eyes so I like it

    for (Square s = 0; s < SquareTotal; s++) {

        PieceInfo info; info.PieceType = PieceType; info.s = s;

        KeyToMaskMap[s] = GetKeyPairForSquare(info, MagicsBuff[s]);

    }

}