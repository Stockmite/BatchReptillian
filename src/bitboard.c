#include <stdlib.h>
#include <stdbool.h>

#include <stdio.h>

#include <math.h>

#include "misc.h"

#define BITBOARD

typedef unsigned long long BitBoard;
typedef BitBoard* BBlist;
typedef unsigned long long LLU;
typedef unsigned short int Square;

typedef enum {Black,White} Side;
typedef enum {Rook, Knight, Bishop, Queen, King, Pawn, Citizen} Piece;

#define SideCount 2
#define PieceTypeCount 7

#define FileCount 8
#define RankCount 8
#define PossibleDiagonals 64
#define PossibleAntiDs 64

#define SquareTotal 64

#define EmptyBoard 0ull
#define NoSquares 0ull

#define Rank8 0xFF00000000000000ull
#define Rank1 0xFFull

#define hFile 0x8080808080808080ull
#define aFile 0x101010101010101ull
typedef struct {
    Piece PiecePerSquare[SquareTotal];

    BitBoard PieceBitBoards[PieceTypeCount];

    BitBoard Sides[SideCount];

    int SideToMove;

    int HalfMoveClock;

    unsigned char CastlingRights;

    short UnmovedPawns;
    short EnPassantSquares;

} Board;

typedef struct {
    Piece PieceType;
    Square s;
} PieceInfo;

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

short GetSquareRank(Square s) {return (s-GetSquareFile(s))/8;}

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

LLU RMagicNumbers[SquareTotal] = {0llu};
LLU RKeyMaskMap[SquareTotal][4096];

LLU BMagicNumbers[SquareTotal] = {0llu};
LLU BKeyMaskMap[SquareTotal][4096];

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

BitBoard NRay[SquareTotal] = {
    72340172838076672llu,
144680345676153344llu,
289360691352306688llu,
578721382704613376llu,
1157442765409226752llu,
2314885530818453504llu,
4629771061636907008llu,
9259542123273814016llu,
72340172838076416llu,
144680345676152832llu,
289360691352305664llu,
578721382704611328llu,
1157442765409222656llu,
2314885530818445312llu,
4629771061636890624llu,
9259542123273781248llu,
72340172838010880llu,
144680345676021760llu,
289360691352043520llu,
578721382704087040llu,
1157442765408174080llu,
2314885530816348160llu,
4629771061632696320llu,
9259542123265392640llu,
72340172821233664llu,
144680345642467328llu,
289360691284934656llu,
578721382569869312llu,
1157442765139738624llu,
2314885530279477248llu,
4629771060558954496llu,
9259542121117908992llu,
72340168526266368llu,
144680337052532736llu,
289360674105065472llu,
578721348210130944llu,
1157442696420261888llu,
2314885392840523776llu,
4629770785681047552llu,
9259541571362095104llu,
72339069014638592llu,
144678138029277184llu,
289356276058554368llu,
578712552117108736llu,
1157425104234217472llu,
2314850208468434944llu,
4629700416936869888llu,
9259400833873739776llu,
72057594037927936llu,
144115188075855872llu,
288230376151711744llu,
576460752303423488llu,
1152921504606846976llu,
2305843009213693952llu,
4611686018427387904llu,
9223372036854775808llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu
};

BitBoard SRay[SquareTotal] = {0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
1llu,
2llu,
4llu,
8llu,
16llu,
32llu,
64llu,
128llu,
257llu,
514llu,
1028llu,
2056llu,
4112llu,
8224llu,
16448llu,
32896llu,
65793llu,
131586llu,
263172llu,
526344llu,
1052688llu,
2105376llu,
4210752llu,
8421504llu,
16843009llu,
33686018llu,
67372036llu,
134744072llu,
269488144llu,
538976288llu,
1077952576llu,
2155905152llu,
4311810305llu,
8623620610llu,
17247241220llu,
34494482440llu,
68988964880llu,
137977929760llu,
275955859520llu,
551911719040llu,
1103823438081llu,
2207646876162llu,
4415293752324llu,
8830587504648llu,
17661175009296llu,
35322350018592llu,
70644700037184llu,
141289400074368llu,
282578800148737llu,
565157600297474llu,
1130315200594948llu,
2260630401189896llu,
4521260802379792llu,
9042521604759584llu,
18085043209519168llu,
36170086419038336llu};

BitBoard ERay[SquareTotal] = {254llu,
252llu,
248llu,
240llu,
224llu,
192llu,
128llu,
0llu,
65024llu,
64512llu,
63488llu,
61440llu,
57344llu,
49152llu,
32768llu,
0llu,
16646144llu,
16515072llu,
16252928llu,
15728640llu,
14680064llu,
12582912llu,
8388608llu,
0llu,
4261412864llu,
4227858432llu,
4160749568llu,
4026531840llu,
3758096384llu,
3221225472llu,
2147483648llu,
0llu,
1090921693184llu,
1082331758592llu,
1065151889408llu,
1030792151040llu,
962072674304llu,
824633720832llu,
549755813888llu,
0llu,
279275953455104llu,
277076930199552llu,
272678883688448llu,
263882790666240llu,
246290604621824llu,
211106232532992llu,
140737488355328llu,
0llu,
71494644084506624llu,
70931694131085312llu,
69805794224242688llu,
67553994410557440llu,
63050394783186944llu,
54043195528445952llu,
36028797018963968llu,
0llu,
18302628885633695744llu,
18158513697557839872llu,
17870283321406128128llu,
17293822569102704640llu,
16140901064495857664llu,
13835058055282163712llu,
9223372036854775808llu,
0llu};

BitBoard WRay[SquareTotal] = {0llu,
1llu,
3llu,
7llu,
15llu,
31llu,
63llu,
127llu,
0llu,
256llu,
768llu,
1792llu,
3840llu,
7936llu,
16128llu,
32512llu,
0llu,
65536llu,
196608llu,
458752llu,
983040llu,
2031616llu,
4128768llu,
8323072llu,
0llu,
16777216llu,
50331648llu,
117440512llu,
251658240llu,
520093696llu,
1056964608llu,
2130706432llu,
0llu,
4294967296llu,
12884901888llu,
30064771072llu,
64424509440llu,
133143986176llu,
270582939648llu,
545460846592llu,
0llu,
1099511627776llu,
3298534883328llu,
7696581394432llu,
16492674416640llu,
34084860461056llu,
69269232549888llu,
139637976727552llu,
0llu,
281474976710656llu,
844424930131968llu,
1970324836974592llu,
4222124650659840llu,
8725724278030336llu,
17732923532771328llu,
35747322042253312llu,
0llu,
72057594037927936llu,
216172782113783808llu,
504403158265495552llu,
1080863910568919040llu,
2233785415175766016llu,
4539628424389459968llu,
9151314442816847872llu};

BitBoard NERay[SquareTotal] = {9241421688590303744llu,
36099303471055872llu,
141012904183808llu,
550831656960llu,
2151686144llu,
8404992llu,
32768llu,
0llu,
4620710844295151616llu,
9241421688590303232llu,
36099303471054848llu,
141012904181760llu,
550831652864llu,
2151677952llu,
8388608llu,
0llu,
2310355422147510272llu,
4620710844295020544llu,
9241421688590041088llu,
36099303470530560llu,
141012903133184llu,
550829555712llu,
2147483648llu,
0llu,
1155177711056977920llu,
2310355422113955840llu,
4620710844227911680llu,
9241421688455823360llu,
36099303202095104llu,
141012366262272llu,
549755813888llu,
0llu,
577588851233521664llu,
1155177702467043328llu,
2310355404934086656llu,
4620710809868173312llu,
9241421619736346624llu,
36099165763141632llu,
140737488355328llu,
0llu,
288793326105133056llu,
577586652210266112llu,
1155173304420532224llu,
2310346608841064448llu,
4620693217682128896llu,
9241386435364257792llu,
36028797018963968llu,
0llu,
144115188075855872llu,
288230376151711744llu,
576460752303423488llu,
1152921504606846976llu,
2305843009213693952llu,
4611686018427387904llu,
9223372036854775808llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu};

BitBoard SERay[SquareTotal] = {0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
2llu,
4llu,
8llu,
16llu,
32llu,
64llu,
128llu,
0llu,
516llu,
1032llu,
2064llu,
4128llu,
8256llu,
16512llu,
32768llu,
0llu,
132104llu,
264208llu,
528416llu,
1056832llu,
2113664llu,
4227072llu,
8388608llu,
0llu,
33818640llu,
67637280llu,
135274560llu,
270549120llu,
541097984llu,
1082130432llu,
2147483648llu,
0llu,
8657571872llu,
17315143744llu,
34630287488llu,
69260574720llu,
138521083904llu,
277025390592llu,
549755813888llu,
0llu,
2216338399296llu,
4432676798592llu,
8865353596928llu,
17730707128320llu,
35461397479424llu,
70918499991552llu,
140737488355328llu,
0llu,
567382630219904llu,
1134765260439552llu,
2269530520813568llu,
4539061024849920llu,
9078117754732544llu,
18155135997837312llu,
36028797018963968llu,
0llu};

BitBoard NWRay[SquareTotal] = {0llu,
256llu,
66048llu,
16909312llu,
4328785920llu,
1108169199616llu,
283691315109888llu,
72624976668147712llu,
0llu,
65536llu,
16908288llu,
4328783872llu,
1108169195520llu,
283691315101696llu,
72624976668131328llu,
145249953336262656llu,
0llu,
16777216llu,
4328521728llu,
1108168671232llu,
283691314053120llu,
72624976666034176llu,
145249953332068352llu,
290499906664136704llu,
0llu,
4294967296llu,
1108101562368llu,
283691179835392llu,
72624976397598720llu,
145249952795197440llu,
290499905590394880llu,
580999811180789760llu,
0llu,
1099511627776llu,
283673999966208llu,
72624942037860352llu,
145249884075720704llu,
290499768151441408llu,
580999536302882816llu,
1161999072605765632llu,
0llu,
281474976710656llu,
72620543991349248llu,
145241087982698496llu,
290482175965396992llu,
580964351930793984llu,
1161928703861587968llu,
2323857407723175936llu,
0llu,
72057594037927936llu,
144115188075855872llu,
288230376151711744llu,
576460752303423488llu,
1152921504606846976llu,
2305843009213693952llu,
4611686018427387904llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu};

BitBoard SWRay[SquareTotal] = {0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
0llu,
1llu,
2llu,
4llu,
8llu,
16llu,
32llu,
64llu,
0llu,
256llu,
513llu,
1026llu,
2052llu,
4104llu,
8208llu,
16416llu,
0llu,
65536llu,
131328llu,
262657llu,
525314llu,
1050628llu,
2101256llu,
4202512llu,
0llu,
16777216llu,
33619968llu,
67240192llu,
134480385llu,
268960770llu,
537921540llu,
1075843080llu,
0llu,
4294967296llu,
8606711808llu,
17213489152llu,
34426978560llu,
68853957121llu,
137707914242llu,
275415828484llu,
0llu,
1099511627776llu,
2203318222848llu,
4406653222912llu,
8813306511360llu,
17626613022976llu,
35253226045953llu,
70506452091906llu,
0llu,
281474976710656llu,
564049465049088llu,
1128103225065472llu,
2256206466908160llu,
4512412933881856llu,
9024825867763968llu,
18049651735527937llu,};

BitBoard GetLSB(BitBoard BB) {

    return BB & -BB;

}

BitBoard GetMSB(BitBoard BB) {

    BitBoard LSB;

    while (BB) {LSB = GetLSB(BB); BB ^= LSB;}

    return LSB; //Except it's now the opposite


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

BitBoard GetAllPieces(Board Position) {return Position.Sides[White] | Position.Sides[Black];}

BitBoard IsValidDestination(Square Dest, Square Origin) {

    if ((Dest > 63) || (Dest < 0)) {return NoSquares;}

    return (abs((GetSquareFile(Dest)) - GetSquareFile(Origin)) <= 2) ? SquareBB(Dest) : NoSquares;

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

BitBoard GetRayFromSquare(Square s, int Direction) {

    switch (Direction) {
        case N:
            return NRay[s];
            break;
        case S:
            return SRay[s];
            break;
        case E:
            return ERay[s];
            break;
        case W:
            return WRay[s];
            break;
        case NW:
            return NWRay[s];
            break;
        case NE:
            return NERay[s];
            break;
        case SE:
            return SERay[s];
            break;
        case SW:
            return SWRay[s];
            break;
    }
}

BitBoard RayAttack(Square location, BitBoard AllPieces, int Direction) {

    BitBoard Ray = NoSquares;
    BitBoard BaseRay = GetRayFromSquare(location, Direction);

    BitBoard FirstBlocker = EmptyBoard;

    Ray = BaseRay;
    if (BaseRay & AllPieces) {
        switch (Direction > 0) {
        case true:
            FirstBlocker = GetLSB(BaseRay & AllPieces);
            break;
        case false:
            FirstBlocker = GetMSB(BaseRay & AllPieces);
            break;
        }

        Ray = BaseRay ^ GetRayFromSquare(log2(FirstBlocker), Direction);
    }

    return Ray;
}

BitBoard CalculateAim(Square location, BitBoard AllPieces, Piece PieceType) {

    BitBoard AimMask = NoSquares;

    //Shhh, you have NOT seen this anywhere else, shush
    int BishopDirections[4] = {NE, NW, SW, SE};
    int RookDirections[4] = {N, W, S, E};

    for (int DirIndex = 0; DirIndex < 4; DirIndex++) {

        int Direction = (PieceType == Rook) ? RookDirections[DirIndex] : BishopDirections[DirIndex];

        AimMask |= RayAttack(location, AllPieces, Direction);
    }

    return AimMask;

}

BitBoard TraceRay(Square s1, Square s2) {

    int Directions[8] = {N, NW, W, SW, S, SE, E, NE};

    for (int ind = 0; ind < 8; ind++) {

        int Direction = Directions[ind];

        BitBoard Ray = RayAttack(s1, EmptyBoard, Direction);

        if (SquareBB(s2) & Ray) {return Ray;}

    }

    return NoSquares;

}

BitBoard GetOccupancyMask(Square location, BitBoard AllPieces, Piece PieceType) {

    BitBoard RelevantBits = NoSquares;

    switch (PieceType) {
        case Bishop:
            RelevantBits = CalculateAim(location, EmptyBoard, PieceType) & ~(aFile|hFile|Rank1|Rank8);
            break;
        case Rook:
            RelevantBits |= (RayAttack(location, EmptyBoard, N) & ~Rank8);
            RelevantBits |= (RayAttack(location, EmptyBoard, S) & ~Rank1);
            RelevantBits |= (RayAttack(location, EmptyBoard, W) & ~aFile);
            RelevantBits |= (RayAttack(location, EmptyBoard, E) & ~hFile);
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
    int Shift = RookShifts[s];

    LLU KeyToMaskMap[4096];
    for (int i = 0; i < MaxBlockCount; i++) {KeyToMaskMap[i] = NoSquares;}

    for (int blockind = 0; blockind < MaxBlockCount; blockind++) {

        int AllegedKey = (int)((num * BlockerMasks[blockind]) >> (64-Shift));

        if (KeyToMaskMap[AllegedKey] == NoSquares) 
        {KeyToMaskMap[AllegedKey] = AttackPerBlock[blockind];}

        else if (KeyToMaskMap[AllegedKey] != AttackPerBlock[blockind]) {

            return false;

        }

    }

    return true;

}

LLU GetMagicForSquare(PieceInfo info) {

    Piece PieceType = info.PieceType; Square s = info.s;
    BitBoard * BlockerMasks;
    BitBoard * AttackPerBlock;

    GetBlockerAndAttackMasks(&BlockerMasks, &AttackPerBlock, info);

    LLU PotentialNumber = 0;
    bool HasNumberBeenFound = false;

    int Shift = (PieceType == Rook) ? RookShifts[s] : BishopShifts[s];

    LLU MinimumVal = 1llu < (63 - Shift);

    while (!HasNumberBeenFound) {

        //We want a massive number with a low pop count, so we do this lol
        PotentialNumber = Random_LLU() & Random_LLU() & Random_LLU();

        if (MinimumVal > PotentialNumber) {continue;}
        HasNumberBeenFound = IsMagic(PotentialNumber, BlockerMasks, AttackPerBlock, info);
    }


    free(BlockerMasks);
    BlockerMasks = NULL;
        
    free(AttackPerBlock);
    AttackPerBlock = NULL;

    return PotentialNumber;

}

void GenerateMagics(Piece PieceType) {

    for (Square s = 0; s < SquareTotal; s++) {

        PieceInfo info; info.PieceType = PieceType; info.s = s;
        
        LLU MagicNumber = GetMagicForSquare(info);
        
        if (PieceType==Rook) {
            RMagicNumbers[s] = MagicNumber;
        } else {
            BMagicNumbers[s] = MagicNumber;
        }

    }

}

void GetKeyPairForSquare(PieceInfo info, LLU MagicNumber) {

    Piece PieceType = info.PieceType; Square s = info.s;

    int Shift = (PieceType == Rook) ? RookShifts[s] : BishopShifts[s];
    int MaxBlockCount = (1 << Shift);

    LLU* KeyMapOnSquare = (PieceType==Rook) ? RKeyMaskMap[s] : BKeyMaskMap[s];

    for (int i = 0; i < MaxBlockCount; i++) {KeyMapOnSquare[s] = NoSquares;}

    BitBoard BaseMask = (PieceType==Rook) ? RBaseMasks[s] : BBaseMasks[s];

    for (int blockind = 0; blockind < (MaxBlockCount); blockind++) {

        BitBoard OccupancyMask = GetOccupancyMaskFromIndex(blockind, BaseMask);
        BitBoard AttackMask = CalculateAim(s, OccupancyMask, PieceType);

        int key = (MagicNumber * OccupancyMask) >> (64-Shift);
        KeyMapOnSquare[key] = AttackMask;

    }
}

void GetMasksPerKeys(LLU MagicsBuff[SquareTotal], Piece PieceType) {

    //Clearly more inefficient than building this functionality directly into the GenerateMagics
    //Func. Oh well, it's more pleasing for the eyes so I like it

    for (Square s = 0; s < SquareTotal; s++) {

        PieceInfo info; info.PieceType = PieceType; info.s = s;

        GetKeyPairForSquare(info, MagicsBuff[s]);

    }

}

void EnableRookMagics() {

    #define ROOK_MAGICS_ENABLED

    GenerateMagics(Rook);
    GetMasksPerKeys(RMagicNumbers, Rook);

}

void EnableBishopMagics() {

    #define BISHOP_MAGICS_ENABLED

    GenerateMagics(Bishop);
    GetMasksPerKeys(BMagicNumbers, Bishop);

}

void EnableGeneralMagics() {

    EnableRookMagics();
    EnableBishopMagics();

}