#line 2 "D:\\usr\\RpgUS\\prog\\source\\snddtbl.cpp"
// The common sound-effect bank stores its file offset, header size and sample size in bytes.
unsigned int commseTbl[] = { 0, 25648, 1242000 };

#include "source/sndSYS.h"
#include "source/seWavTbl.h"

// The loader skips a sequence bank when its file offset is -1.
#define NO_SEQUENCE_BANK                                                                                                                                                 \
    {                                                                                                                                                                    \
        -1, -1, -1, -1, -1, -1                                                                                                                                           \
    }

static SQ_LOAD typeA[10] = {
    { 0x1183800, 2272, 2832, 2848, 0, 594080 },
    { 0x1183800, 2272, 2832, 2848, 0, 594080 },
    { 0x1183800, 2272, 2832, 2848, 0, 594080 },
    { 0x1183800, 2272, 2832, 2848, 0, 594080 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
};

static char typeAplayType[8] = { 0, 0, 0, 0, -1, -1, -1, -1 };

static SQ_LOAD typeC[10] = {
    { 0x107d800, 2496, 3408, 7552, 0, 516832 },
    { 0x107d800, 2496, 3408, 7552, 0, 516832 },
    { 0x10ff800, 2864, 2512, 7568, 432, 526144 },
    { 0x107d800, 2496, 3408, 7552, 0, 516832 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
};

static char typeCplayType[8] = { 0, 0, 1, 0, -1, -1, -1, -1 };

static SQ_LOAD typeE[10] = {
    { 0x1471800, 2400, 4544, 4176, 368, 539520 },
    { 0x1471800, 2400, 4544, 4176, 368, 539520 },
    { 0x14f8800, 1680, 0, 4176, 560, 505696 },
    { 0x1471800, 2400, 4544, 4176, 368, 539520 },
    { 0x1576000, 2224, 4576, 4176, 176, 566128 },
    { 0x1576000, 2224, 4576, 4176, 176, 566128 },
    { 0x1603800, 1840, 0, 4176, 400, 533088 },
    { 0x1603800, 1840, 0, 4176, 400, 533088 },
    NO_SEQUENCE_BANK,
    { 0 },
};

static char typeEplayType[8] = { 1, 1, 2, 1, 1, 1, 2, 2 };

static SQ_LOAD typeG[10] = {
    { 0xeef800, 2192, 4976, 5664, 0, 556160 },
    { 0xeef800, 2192, 4976, 5664, 0, 556160 },
    { 0xf7b000, 1952, 3680, 5664, 0, 467520 },
    { 0xeef800, 2192, 4976, 5664, 0, 556160 },
    { 0xff0800, 1488, 10192, 5664, 10032, 547152 },
    { 0xff0800, 1488, 10192, 5664, 10032, 547152 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
};

static char typeGplayType[8] = { 0, 0, 0, 0, 2, 2, -1, -1 };

static SQ_LOAD typeI[10] = {
    { 0xd63800, 1984, 6496, 3200, 0, 379888 },
    { 0xd63800, 1984, 6496, 3200, 0, 379888 },
    { 0xdc3800, 1728, 0, 3248, 432, 379888 },
    { 0xd63800, 1984, 6496, 3200, 0, 379888 },
    { 0xe14000, 2160, 4096, 3248, 176, 519920 },
    { 0xe14000, 2160, 4096, 3248, 176, 519920 },
    { 0xe95800, 1504, 0, 3248, 176, 360848 },
    { 0xe95800, 1504, 0, 3248, 176, 360848 },
    NO_SEQUENCE_BANK,
    { 0 },
};

static char typeIplayType[8] = { 0, 0, 2, 0, 1, 1, 2, 2 };

static SQ_LOAD typeK[10] = {
    { 0xbcc000, 1120, 6064, 832, 0, 483152 },
    { 0xbcc000, 1120, 6064, 832, 0, 483152 },
    { 0xc44000, 1184, 0, 832, 432, 280976 },
    { 0xbcc000, 1120, 6064, 832, 0, 483152 },
    { 0xc8a000, 1440, 6064, 832, 176, 557232 },
    { 0xc8a000, 1440, 6064, 832, 176, 557232 },
    { 0xd15000, 960, 0, 832, 176, 319216 },
    { 0xd15000, 960, 0, 832, 176, 319216 },
    NO_SEQUENCE_BANK,
    { 0 },
};

static char typeKplayType[8] = { 0, 0, 2, 0, 1, 1, 2, 2 };

static SQ_LOAD typeM[10] = {
    { 0x993800, 2016, 11488, 4432, 0, 593568 },
    { 0x993800, 2016, 11488, 4432, 0, 593568 },
    { 0xa29000, 1776, 0, 4240, 432, 521520 },
    { 0x993800, 2016, 11488, 4432, 0, 593568 },
    { 0xaaa800, 2256, 7632, 4240, 176, 602752 },
    { 0xaaa800, 2256, 7632, 4240, 176, 602752 },
    { 0xb41800, 1520, 0, 4240, 176, 559760 },
    { 0xb41800, 1520, 0, 4240, 176, 559760 },
    NO_SEQUENCE_BANK,
    { 0 },
};

static char typeMplayType[8] = { 0, 0, 2, 0, 1, 1, 2, 2 };

static SQ_LOAD typeO[10] = {
    { 0x764800, 2480, 4144, 11328, 0, 570208 },
    { 0x764800, 2480, 4144, 11328, 0, 570208 },
    { 0x7f4800, 2832, 3616, 11056, 432, 581536 },
    { 0x764800, 2480, 4144, 11328, 0, 570208 },
    { 0x887000, 2592, 3616, 11056, 176, 566336 },
    { 0x887000, 2592, 3616, 11056, 176, 566336 },
    { 0x916000, 1744, 448, 11056, 176, 499200 },
    { 0x916000, 1744, 448, 11056, 176, 499200 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
};

static char typeOplayType[8] = { 0, 0, 2, 0, 1, 1, 2, 2 };

static SQ_LOAD piroshi[1] = {
    { 0x1217000, 2512, 6560, 7680, 0, 336464 },
};

static char piroshiPlayType[1] = { 0 };

SQ_LOAD* sqDataField[12] = {
    typeA, typeA, typeC, typeC, typeE, typeG, typeG, typeI, typeK, typeM, typeO, piroshi,
};

char* playTypeTbl[12] = {
    typeAplayType, typeAplayType, typeCplayType, typeCplayType, typeEplayType, typeGplayType,
    typeGplayType, typeIplayType, typeKplayType, typeMplayType, typeOplayType, piroshiPlayType,
};

SQ_LOAD sqDataDungeon[11] = {
    { 0x12f8000, 2704, 8928, 12720, 0, 575520 },
    { 0x182a800, 2240, 1712, 1792, 0, 543008 },
    { 0x138b000, 2304, 5600, 3264, 0, 449440 },
    { 0x13fc000, 1520, 0, 4896, 448, 472176 },
    { 0x1688000, 2880, 7424, 13360, 5936, 566576 },
    { 0x18b1000, 2464, 1712, 1792, 5936, 578048 },
    { 0x171a000, 2800, 5936, 3424, 5936, 545104 },
    { 0x17a4000, 1856, 0, 4896, 6256, 535280 },
    { 0x1471800, 2400, 4544, 4176, 368, 539520 },
    { 0x1471800, 2400, 4544, 4176, 368, 539520 },
    { 0x1941800, 1664, 0, 1600, 432, 533040 },
};

char dungeonPlayType[11] = { 0, 0, 0, 2, 1, 1, 1, 2, 1, 1, 1 };

SQ_LOAD sqDataTown[12] = {
    { 0x28e000, 1440, 20144, 0, 0, 415424 },
    { 0x2f9000, 3440, 29360, 2384, 10032, 563328 },
    { 0x38e800, 2224, 14096, 2384, 0, 420832 },
    { 0x523000, 2208, 3984, 2384, 10032, 599040 },
    { 0x5ba800, 2272, 1616, 2384, 0, 590016 },
    NO_SEQUENCE_BANK,
    { 0x64d000, 1648, 20144, 0, 5936, 457136 },
    { 0x6c4000, 3664, 29360, 2384, 15712, 605040 },
    { 0x3fa800, 2640, 11376, 2384, 5936, 576704 },
    { 0x48d000, 2304, 2128, 2384, 15712, 590752 },
    { 0x5ba800, 2272, 1616, 2384, 0, 590016 },
    NO_SEQUENCE_BANK,
};

SQ_LOAD sqDataTitle[1] = {
    { 0x136000, 1376, 1920, 0, 0, 581424 },
};

SQ_LOAD sqDataDesktop[6] = {
    { 0x1c5000, 1648, 416, 0, 0, 483968 },
    { 0x2579000, 2288, 10224, 0, 0, 431136 },
    { 0x25e6000, 1280, 5120, 0, 0, 367200 },
    { 0x2642000, 1840, 7808, 0, 0, 586896 },
    { 0x26d4000, 1616, 11888, 0, 0, 439840 },
    { 0x2743000, 1408, 10976, 0, 0, 551072 },
};

SQ_LOAD sqDataToppage[1] = {
    { 0x23c800, 832, 960, 0, 0, 329792 },
};

SQ_LOAD sqDataEvent[127] = {
    NO_SEQUENCE_BANK,
    { 0x1b03000, 1296, 4880, 0, 0, 466096 },
    { 0x1d69800, 1488, 5200, 0, 0, 435520 },
    { 0x1dd6000, 1600, 6992, 0, 0, 593104 },
    { 0x1e69800, 1584, 10160, 0, 0, 521968 },
    { 0x1eec000, 2096, 6448, 0, 0, 581376 },
    { 0x1f7c800, 1744, 4016, 0, 0, 580096 },
    { 0x200c000, 1536, 8624, 0, 0, 571056 },
    { 0x209a000, 2704, 5696, 1568, 0, 595504 },
    { 0x1b77000, 1584, 11824, 0, 0, 557648 },
    { 0x1b77000, 1584, 11824, 0, 0, 557648 },
    { 0x1b77000, 1584, 11824, 0, 0, 557648 },
    { 0x212e000, 1520, 3376, 0, 0, 561808 },
    { 0x19c5000, 2816, 7520, 0, 0, 598192 },
    NO_SEQUENCE_BANK,
    { 0x1a5a800, 1344, 800, 800, 0, 124576 },
    { 0x1c03000, 1232, 800, 0, 10032, 491344 },
    NO_SEQUENCE_BANK,
    { 0xd63800, 1984, 6496, 3200, 0, 379888 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1a7a000, 736, 7200, 0, 0, 552544 },
    NO_SEQUENCE_BANK,
    { 0x1a7a000, 736, 7200, 0, 0, 552544 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1a7a000, 736, 7200, 0, 0, 552544 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1c7e000, 1216, 1136, 0, 10032, 444336 },
    { 0x126e000, 1440, 1600, 0, 10032, 549744 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1a7a000, 736, 7200, 0, 0, 552544 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1a7a000, 736, 7200, 0, 0, 552544 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1cee000, 1248, 1392, 0, 10032, 490896 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    { 0x1a7a000, 736, 7200, 0, 0, 552544 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
};

char eventPlayType[128] = {
    -1, 4, 4, 4, 4, 4, 4, 4, 0, 4, 4, 4, 4, 0, 0, 3,
    1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
};

SQ_LOAD sqDataStream[28] = {
    { 0x2313800, 2160, 10752, 0, 0, 663936 },
    NO_SEQUENCE_BANK,
    { 0x2483800, 912, 1744, 0, 0, 341488 },
    { 0x1b03000, 1296, 4880, 0, 0, 466096 },
    { 0x22b5800, 928, 9424, 10032, 0, 362592 },
    { 0x21b9000, 1312, 5600, 0, 0, 288336 },
    NO_SEQUENCE_BANK,
    { 0x24d8000, 2096, 2656, 8608, 10032, 634224 },
    NO_SEQUENCE_BANK,
    { 0x2483800, 912, 1744, 0, 0, 341488 },
    { 0x23b9800, 896, 10768, 0, 0, 365776 },
    { 0x2416000, 1040, 1280, 0, 0, 442672 },
    { 0x2483800, 912, 1744, 0, 0, 341488 },
    { 0x2201800, 1712, 2080, 5936, 0, 725104 },
    { 0x23b9800, 896, 10768, 0, 0, 365776 },
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
    NO_SEQUENCE_BANK,
};

// Mutation: the BGM wave bank directory moved here from seWavTbl
VOICE_DATA bgmWavTbl[] = {
    { 0x0, 16941056 },
    { 0x1028000, 46073124 },
    { 0x3C18800, 36812964 },
    { 0x5F34800, 856064 },
    { 0x6005800, 1118208 },
    { 0x6116800, 7022592 },
    { 0x67C9000, 1207296 },
    { 0x68F0000, 20386816 },
    { 0x0, 0 },
};
